#include "Backend.h"
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>
#include "BuildInfo.h"
#include <llvm/Config/llvm-config.h>
#include <llvm/IR/LegacyPassManager.h>
#include <llvm/MC/TargetRegistry.h>
#include <llvm/Passes/PassBuilder.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/Program.h>
#include <llvm/Support/TargetSelect.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Target/TargetMachine.h>
#include <llvm/Target/TargetOptions.h>
#include <llvm/TargetParser/Host.h>
#include <llvm/TargetParser/Triple.h>

Backend::Backend() = default;

Backend::~Backend() = default;

bool Backend::Initialize(llvm::Module& module, std::string& error)
{
	llvm::InitializeNativeTarget();
	llvm::InitializeNativeTargetAsmPrinter();

	const std::string name = llvm::sys::getDefaultTargetTriple();
	llvm::TargetOptions options;

#if LLVM_VERSION_MAJOR >= 21
	const llvm::Triple triple(name);
	const llvm::Target* target = llvm::TargetRegistry::lookupTarget(triple, error);
	if (!target)
		return false;
	mMachine.reset(target->createTargetMachine(triple, "generic", "", options, llvm::Reloc::PIC_));
	module.setTargetTriple(triple);
#elif LLVM_VERSION_MAJOR >= 19
	const llvm::Triple triple(name);
	const llvm::Target* target = llvm::TargetRegistry::lookupTarget(name, error);
	if (!target)
		return false;
	mMachine.reset(target->createTargetMachine(triple, "generic", "", options, llvm::Reloc::PIC_));
	module.setTargetTriple(name);
#else
	const llvm::Target* target = llvm::TargetRegistry::lookupTarget(name, error);
	if (!target)
		return false;
	mMachine.reset(target->createTargetMachine(name, "generic", "", options, llvm::Reloc::PIC_));
	module.setTargetTriple(name);
#endif

	if (!mMachine) {
		error = "cannot create a target machine for " + name;
		return false;
	}
	module.setDataLayout(mMachine->createDataLayout());
	return true;
}

void Backend::Optimize(llvm::Module& module, OptLevel level) {
	llvm::LoopAnalysisManager loops;
	llvm::FunctionAnalysisManager functions;
	llvm::CGSCCAnalysisManager cgscc;
	llvm::ModuleAnalysisManager modules;


	llvm::PassBuilder builder(mMachine.get());
	builder.registerModuleAnalyses(modules);
	builder.registerCGSCCAnalyses(cgscc);
	builder.registerFunctionAnalyses(functions);
	builder.registerLoopAnalyses(loops);
	builder.crossRegisterProxies(loops, functions, cgscc, modules);

	llvm::OptimizationLevel wanted = llvm::OptimizationLevel::O0;
	if (level == OptLevel::O1) {
		wanted = llvm::OptimizationLevel::O1;
	}
	else if (level == OptLevel::O2) {
		wanted = llvm::OptimizationLevel::O2;
	}
	else if (level == OptLevel::O3) {
		wanted = llvm::OptimizationLevel::O3;
	}

	llvm::ModulePassManager pipeline = level == OptLevel::O0
		? builder.buildO0DefaultPipeline(wanted)
		: builder.buildPerModuleDefaultPipeline(wanted);
	pipeline.run(module, modules);
}

bool Backend::EmitObject(
	llvm::Module& module,
	const std::string& path,
	std::string& error)
{
	std::error_code code;
	llvm::raw_fd_ostream out(path, code, llvm::sys::fs::OF_None);
	if(code) {
		error = "cannot write '" + path + "': " + code.message();
		return false;
	}

	llvm::legacy::PassManager passes;
#if LLVM_VERSION_MAJOR >= 18
	const auto kind = llvm::CodeGenFileType::ObjectFile;
#else
	const auto kind = llvm::CGFT_ObjectFile;
#endif
	if (mMachine->addPassesToEmitFile(passes, out, nullptr, kind)) {
		error = "the target cannot emit object files";
		return false;
	}
	passes.run(module);
	out.flush();
	return true;
}

bool Backend::Link(
	const std::string& object,
	const std::string& shim,
	const std::string& output,
	bool debug,
	std::string& error)
{
	std::string compiler(bytelite::build::CLANGXX);
	if (compiler.empty() || !std::filesystem::exists(compiler)) {
		auto found = llvm::sys::findProgramByName("clang++");
		if (!found) {
			error = "cannot find clang++; set BYTELET_LLVM_ROOT or add it to PATH";
			return false;
		}
		compiler = *found;
	}

	const std::string sourceDir(bytelite::build::SOURCEDIR);
	const std::string runtimeDir = sourceDir + "/backend/runtime/";
	const std::string runtimeCpp = runtimeDir + "Runtime.cpp";

	std::filesystem::path cacheDir = std::filesystem::temp_directory_path() / "bytelite-cache";
	std::filesystem::create_directories(cacheDir);

	auto write_mtime = [](const std::string& path) -> std::filesystem::file_time_type {
		std::error_code ec;
		auto t = std::filesystem::last_write_time(path, ec);
		if (ec) return std::filesystem::file_time_type::min();
		return t;
	};
	auto runtimeHeaderMtime = write_mtime(runtimeDir + "Runtime.h");
	auto runtimeCppMtime = write_mtime(runtimeCpp);

	std::string runtimeKey = "Runtime_" + std::to_string(runtimeCppMtime.time_since_epoch().count())
		+ "_" + std::to_string(runtimeHeaderMtime.time_since_epoch().count())
		+ (debug ? "_g" : "") + ".o";
	std::filesystem::path runtimeObj = cacheDir / runtimeKey;

	if (!std::filesystem::exists(runtimeObj)) {
		std::vector<std::string> rc = {
			compiler, "-std=c++20", "-c", "-O1",
			runtimeCpp,
			"-I", sourceDir,
			"-o", runtimeObj.string()
		};
		if (debug) rc.push_back("-g");
		std::vector<llvm::StringRef> rargs(rc.begin(), rc.end());
		std::string msg;
		int rc2 = llvm::sys::ExecuteAndWait(compiler, rargs, std::nullopt, {}, 0, 0, &msg);
		if (rc2 != 0) {
			error = "compiling runtime failed: " + (msg.empty() ? "clang++ error" : msg);
			return false;
		}
	}

	const std::string shimPath = output + ".shim.cpp";
	{
		std::ofstream file(shimPath, std::ios::binary);
		if (!file) {
			error = "cannot write '" + shimPath + "'";
			return false;
		}
		file << shim;
	}

	std::vector<std::string> words = {
		compiler,
		"-std=c++20",
		"-O1",
		"-w",
		object,
		shimPath,
		runtimeObj.string(),
		"-I",
		sourceDir,
		"-o",
		output
	};
	if (debug) words.push_back("-g");
	std::vector<llvm::StringRef> arguments(words.begin(), words.end());

	std::string message;
	int rc = llvm::sys::ExecuteAndWait(compiler, arguments, std::nullopt, {}, 0, 0, &message);
	std::filesystem::remove(shimPath);
	if (rc != 0) {
		error = message.empty() ? "linking failed" : message;
		return false;
	}
	return true;
}

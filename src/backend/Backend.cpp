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

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <climits>
#endif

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
        mMachine.reset(target->createTargetMachine(triple.str(), "generic", "", options, llvm::Reloc::PIC_));
        module.setTargetTriple(triple.str());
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

namespace {

        std::filesystem::path GetExeDir()
        {
#ifdef _WIN32
                wchar_t buffer[MAX_PATH];
                DWORD len = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
                if (len == 0 || len >= MAX_PATH)
                        return std::filesystem::current_path();
                return std::filesystem::path(buffer).parent_path();
#else
                char buffer[PATH_MAX];
                ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
                if (len <= 0) {
                        auto found = llvm::sys::findProgramByName(bytelite::build::CLINAME);
                        if (found && !found->empty())
                                return std::filesystem::path(*found).parent_path();
                        return std::filesystem::current_path();
                }
                buffer[len] = '\0';
                return std::filesystem::path(buffer).parent_path();
#endif
        }

        std::filesystem::path GetInstallRoot()
        {
                return GetExeDir().parent_path();
        }

        std::filesystem::path FindRuntimeLibrary()
        {
                namespace fs = std::filesystem;
                const std::string filename(bytelite::build::RUNTIME_LIB_FILENAME);
                const std::string libSubdir(bytelite::build::INSTALLED_LIB_SUBDIR);
                if (filename.empty() || libSubdir.empty())
                        return {};
                fs::path candidate = GetInstallRoot() / libSubdir / filename;
                if (fs::exists(candidate))
                        return fs::weakly_canonical(candidate);
                return {};
        }

        std::filesystem::path FindIncludeRoot()
        {
                namespace fs = std::filesystem;
                const std::string incSubdir(bytelite::build::INSTALLED_INCLUDE_SUBDIR);
                if (incSubdir.empty())
                        return {};
                fs::path root = GetInstallRoot() / incSubdir;
                if (fs::exists(root / "backend" / "runtime" / "Runtime.h"))
                        return fs::weakly_canonical(root);
                return {};
        }

        std::string ResolveClangDriver(std::string& error)
        {
                namespace fs = std::filesystem;
                std::string compiler(bytelite::build::CLANGXX);
                if (!compiler.empty() && fs::exists(compiler))
                        return compiler;

                auto found = llvm::sys::findProgramByName("clang++");
                if (found && !found->empty())
                        return *found;

                error = "cannot find clang++; set BYTELET_LLVM_ROOT or add it to PATH";
                return "";
        }

}

bool Backend::Link(
        const std::string& object,
        const std::string& shim,
        const std::string& output,
        bool debug,
        std::string& error)
{
        std::string compiler = ResolveClangDriver(error);
        if (compiler.empty())
                return false;

        std::filesystem::path runtimeLib = FindRuntimeLibrary();
        if (runtimeLib.empty()) {
                namespace fs = std::filesystem;
                fs::path tried = GetInstallRoot()
                        / std::string(bytelite::build::INSTALLED_LIB_SUBDIR)
                        / std::string(bytelite::build::RUNTIME_LIB_FILENAME);
                error = "Bytelite runtime library '" + std::string(bytelite::build::RUNTIME_LIB_FILENAME)
                        + "' was not found at '" + tried.string() + "'";
                return false;
        }

        std::filesystem::path includeRoot = FindIncludeRoot();
        if (includeRoot.empty()) {
                error = "Bytelite native headers were not found under '"
                        + std::string(bytelite::build::INSTALLED_INCLUDE_SUBDIR) + "'";
                return false;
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
                "-I", includeRoot.string(),
                object,
                shimPath,
                runtimeLib.string(),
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

#include <iostream>
#include <string_view>
#include "BuildInfo.h"
#include <filesystem>
#include <fstream>
#include "frontend/Lexer.h"
#include <sstream>
#include <vector>
#include "frontend/Parser.h"
#include "semantic/TypeTable.h"
#include "diagnostics/Diagnostic.h"
#include "SelfTest.h"
#include <memory>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>
#include "runtime/NativeRegistry.h"
#include "semantic/FunctionTable.h"
#include "semantic/SemanticAnalyzer.h"
#include "stdlib/StdLib.h"
#include "backend/Backend.h"
#include "backend/Shim.h"
#include "backend/CodeGen.h"

namespace {
	using namespace bytelet::build;
	constexpr int EXITOK = 0;
	constexpr int EXITUSAGE = 64;
	constexpr int EXITDATAERR = 65;
	constexpr int EXITNOINPUT = 66;
	constexpr int EXITSOFTWARE = 70;

	void printVersion() {
		std::cout << CLINAME << ' ' << VERSION << "\n";
	}

	void printHelp() {
		std::cout
			<< LANGUAGENAME << ' ' << VERSION << " - a small scripting language\n\n"
			<< "Usage:\n"
			<< "  " << CLINAME << " <script" << FILEEXTENSION << ">                  Run a script (not implemented yet)\n"
			<< "  " << CLINAME << " build <script" << FILEEXTENSION << "> [-o <exe>] [-O0..-O3] [--emit-ir]   Compile natively\n"
			<< "  " << CLINAME << " --version                     Print version\n"
			<< "  " << CLINAME << " --help                        Print this help\n";
	}

	bool ReadFile(const std::string& path, std::string& out) {
		std::ifstream f(path, std::ios::binary);
		if (!f) return false;
		std::stringstream buff;
		buff << f.rdbuf();
		out = buff.str();
		return true;
	}
}

[[nodiscard]]
[[nodiscard]]
int DumpTokens(const std::string& path) {
	std::string source;
	if (!ReadFile(path, source)) {
		std::cerr << "error: cannot open '" << path << "'\n";
		return EXITNOINPUT;
	}

	Lexer lexer(source);
	std::vector<Token> tokens = lexer.Tokenize();

	for (const auto& token : tokens) {
		std::cout << "[" << token.line << ":" << token.column << "] "
			<< token.lexeme << " | " << TokenTypeName(token.type) << "\n";
	}

	DiagnosticList diags;
	for (const auto& err : lexer.errors()) {
		diags.Add(Stage::Lexer, path, err.line, err.column, err.msg);
	}
	if (diags.HasErrors()) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}
	return EXITOK;
}

[[nodiscard]]
int PrintProgramAst(const std::string& path) {
	std::string source;
	if (!ReadFile(path, source)) {
		std::cerr << "error: cannot open '" << path << "'\n";
		return EXITNOINPUT;
	}

	DiagnosticList diags;

	Lexer lexer(source);
	std::vector<Token> tokens = lexer.Tokenize();
	for (const auto& err : lexer.errors()) {
		diags.Add(
			Stage::Lexer,
			path,
			err.line,
			err.column,
			err.msg
		);
	}
	if (diags.HasErrors()) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}

	Parser parser(tokens);
	auto program = parser.ParseProgram();
	for (const auto& err : parser.Errors()) {
		diags.Add(
			Stage::Parser,
			path,
			err.line,
			err.column,
			err.msg
		);
	}
	if (diags.HasErrors()) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}

	for (const auto& statement : program) {
		std::cout << statement->ToString() << "\n";
	}
	return EXITOK;
}
[[nodiscard]]
int PrintAst(const std::string& source) {
	DiagnosticList diags;

	Lexer lexer(source);
	std::vector<Token> tokens = lexer.Tokenize();
	for (const auto& err : lexer.errors()) {
		diags.Add
		(
			Stage::Lexer,
			"<expr>",
			err.line,
			err.column,
			err.msg
		);
	}
	if (diags.HasErrors()) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}

	Parser parser(tokens);
	ExpressionPointer tree = parser.ParseExpression();
	for (const auto& err : parser.Errors()) {
		diags.Add(
			Stage::Parser,
			"<expr>",
			err.line,
			err.column,
			err.msg
		);
	}
	if (diags.HasErrors() || !tree) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}

	std::cout << tree->ToString() << "\n";
	return EXITOK;
}
[[nodiscard]]
int DumpTypes(int argc, char* argv[])
{
	if (argc < 3) {
		std::cerr << "error: --types needs at least one type name\n";
		return EXITUSAGE;
	}

	TypeTable table;
	table.DeclareUser("Player", true);

	const Type* first = nullptr;
	for (int i = 2; i < argc; ++i) {
		std::string name = argv[i];
		const Type* type = table.Find(name);
		std::cout << name << " -> ";
		if (type)
			std::cout << type->name;
		else
			std::cout << "unknown type";
		std::cout << '\n';
		if (name == "Int[]" && !first)
			first = type;
	}

	const Type* second = table.Find("Int[]");
	std::cout << "\nInterning check: "
		<< (first == second ? "same pointer" : "different pointer")
		<< '\n';

	return EXITOK;
}

struct BuildOptions {
	std::string output;
	bool emitIr = false;
	bool levelGiven = false;
	OptLevel level = OptLevel::O2;
};

bool RunFrontend(
	const std::string& path,
	const std::string& source,
	TypeTable& types,
	NativeRegistry& natives,
	FunctionTable& functions,
	DiagnosticList& diags,
	std::vector<StatementPointer>& program)
{
	Lexer lexer(source);
	std::vector<Token> tokens = lexer.Tokenize();
	for (const auto& err : lexer.errors()) {
		diags.Add(Stage::Lexer, path, err.line, err.column, err.msg);
	}
	if (diags.HasErrors())
		return false;

	Parser parser(tokens);
	program = parser.ParseProgram();
	for (const auto& err : parser.Errors()) {
		diags.Add(Stage::Parser, path, err.line, err.column, err.msg);
	}
	if (diags.HasErrors())
		return false;

	RegisterStdLib(natives, types);
	SemanticAnalyzer analyzer(types, natives, functions, diags, path);
	analyzer.Analyze(program);
	return !diags.HasErrors();
}

[[nodiscard]]
int BuildProgram(const std::string& path, int argc, char* argv[], int first)
{
	BuildOptions options;
	for (int i = first; i < argc; ++i) {
		std::string_view option = argv[i];
		if (option == "-o") {
			if (i + 1 >= argc) {
				std::cerr << "error: '-o' needs an output path\n";
				return EXITUSAGE;
			}
			options.output = argv[++i];
		}
		else if (option == "--emit-ir") {
			options.emitIr = true;
		}
		else if (option.size() == 3 && option.starts_with("-O") && option[2] >= '0' && option[2] <= '3') {
			options.level = static_cast<OptLevel>(option[2] - '0');
			options.levelGiven = true;
		}
		else {
			std::cerr << "error: unknown build option '" << option << "'\n";
			return EXITUSAGE;
		}
	}

	std::string source;
	if (!ReadFile(path, source)) {
		std::cerr << "error: cannot open '" << path << "'\n";
		return EXITNOINPUT;
	}

	DiagnosticList diags;
	TypeTable types;
	NativeRegistry natives;
	FunctionTable functions;
	std::vector<StatementPointer> program;
	if (!RunFrontend(path, source, types, natives, functions, diags, program)) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}

	CodeGen codegen(types, diags, path);
	if (!codegen.Generate(program)) {
		diags.Print(std::cerr, source);
		return EXITDATAERR;
	}
	if (!diags.Items().empty())
		diags.Print(std::cerr, source);
	std::unique_ptr<llvm::Module> module = codegen.TakeModule();

	Backend backend;
	std::string error;
	if (!backend.Initialize(*module, error)) {
		std::cerr << "error: " << error << "\n";
		return EXITSOFTWARE;
	}

	OptLevel level = options.level;
	if (!options.levelGiven && options.emitIr)
		level = OptLevel::O0;
	backend.Optimize(*module, level);

	if (options.emitIr) {
		module->print(llvm::outs(), nullptr);
		return EXITOK;
	}

	if (options.output.empty()) {
		std::filesystem::path derived(path);
#ifdef _WIN32
		derived.replace_extension(".exe");
#else
		derived.replace_extension("");
#endif
		options.output = derived.string();
	}
#ifdef _WIN32
	else if (!std::filesystem::path(options.output).has_extension()) {
		options.output += ".exe";
	}
#endif

	std::string shim;
	if (!GenerateShim(*module, natives, types, shim, error)) {
		std::cerr << "error: " << error << "\n";
		return EXITSOFTWARE;
	}

	const std::string object = options.output + ".o";
	if (!backend.EmitObject(*module, object, error)) {
		std::cerr << "error: " << error << "\n";
		return EXITSOFTWARE;
	}

	const bool linked = backend.Link(object, shim, options.output, error);
	std::filesystem::remove(object);
	if (!linked) {
		std::cerr << "error: " << error << "\n";
		return EXITSOFTWARE;
	}
	return EXITOK;
}

int main(int argc, char* argv[]) {

	if (argc < 2) {
		std::cerr << "error: no input given\n\n";
		printHelp();
		return EXITUSAGE;
	}

	const std::string_view arg = argv[1];
	if (arg == "--version" || arg == "-v") {
		printVersion();
		return EXITOK;
	}
	if (arg == "--help" || arg == "-h") {
		printHelp();
		return EXITOK;
	}
	if (arg == "--expr") {
		if (argc < 3) {
			std::cerr << "error: --expr needs an expression in quotes\n";
			return EXITUSAGE;
		}
		return PrintAst(argv[2]);
	}
	if (arg == "--types") {
		return DumpTypes(argc, argv);
	}
	if (arg == "--selftest") 
		return RunSelfTest();

	if (arg.starts_with("-")) {
		std::cerr << "error: unknown option '" << arg << "'\n";
		return EXITUSAGE;
	}

	int iCmd = 2;
	std::string path(arg);
	if (arg == "build") {
		if (argc < 3) {
			std::cerr << "error: 'build' needs a script path\n";
			return EXITUSAGE;
		}
		path = argv[2];
		iCmd = 3;
	}
	if (argc > iCmd && std::string_view(argv[iCmd]) == "--tokens") {
		return DumpTokens(path);
	}
	if (argc > iCmd && std::string_view(argv[iCmd]) == "--ast") {
		return PrintProgramAst(path);
	}
	if (arg == "build") {
		return BuildProgram(path, argc, argv, iCmd);
	}
	std::cerr << "error: running scripts is not implemented yet (got '" << arg << ")\n";
	return EXITUSAGE;
}
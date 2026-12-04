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

namespace {
	using namespace bytelet::build;
	constexpr int EXITOK = 0;
	constexpr int EXITUSAGE = 64;
	constexpr int EXITDATAERR = 65;
	constexpr int EXITNOINPUT = 66;

	void printVersion() {
		std::cout << CLINAME << ' ' << VERSION << "\n";
	}

	void printHelp() {
		std::cout
			<< LANGUAGENAME << ' ' << VERSION << " - a small scripting language\n\n"
			<< "Usage:\n"
			<< "  " << CLINAME << " <script" << FILEEXTENSION << ">                  Run a script (not implemented yet)\n"
			<< "  " << CLINAME << " build <script" << FILEEXTENSION << "> -o <exe>   Compile natively (not implemented yet)\n"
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
	std::cerr << "error: running scripts is not implemented yet (got '" << arg << ")\n";
	return EXITUSAGE;
}
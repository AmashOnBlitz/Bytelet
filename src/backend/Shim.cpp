#include "Shim.h"
#include <map>
#include <set>
#include <sstream>
#include <llvm/IR/Function.h>

namespace {

	std::string CType(const Type* type, TypeTable& types, bool isParam)
	{
		if (type == types.Void())
			return "void";
		if (type == types.Int())
			return "long long";
		if (type == types.Float())
			return "double";
		if (type == types.Bool())
			return "bool";
		if (type == types.String())
			return isParam ? "const BlString*" : "BlString*";
		return "";
	}

	std::string Trim(const std::string& text)
	{
		const std::size_t first = text.find_first_not_of(" \t");
		if (first == std::string::npos)
			return "";
		return text.substr(first, text.find_last_not_of(" \t") - first + 1);
	}

	void CollectHeaders(const std::string& list, std::set<std::string>& headers)
	{
		std::stringstream stream(list);
		std::string item;
		while (std::getline(stream, item, ';')) {
			item = Trim(item);
			if (!item.empty())
				headers.insert(item);
		}
	}

}

bool GenerateShim(
	const llvm::Module& module,
	const NativeRegistry& natives,
	TypeTable& types,
	std::string& source,
	std::string& error)
{
	std::map<std::string, const NativeFunction*> byMangled;
	for (const NativeFunction& function : natives.Functions()) {
		if (function.isMethod)
			continue;
		byMangled[function.library + "__" + MangleName(function.name, function.params)] = &function;
	}

	std::set<std::string> headers;
	std::ostringstream body;

	for (const llvm::Function& function : module) {
		if (!function.isDeclaration())
			continue;

		auto found = byMangled.find(function.getName().str());
		if (found == byMangled.end())
			continue;

		const NativeFunction& native = *found->second;
		const std::string result = CType(native.returnType, types, false);
		bool supported = !result.empty();

		std::ostringstream parameters;
		std::ostringstream arguments;
		for (std::size_t i = 0; i < native.params.size(); i++) {
			const std::string type = CType(native.params[i], types, true);
			supported = supported && !type.empty();
			const std::string name = "a" + std::to_string(i);
			parameters << (i ? ", " : "") << type << " " << name;
			arguments << (i ? ", " : "")
					  << (native.params[i] == types.String() ? "ToStd(" + name + ")" : name);
		}

		if (!supported) {
			error = "'" + native.library + "." + native.name + "' uses a type that cannot cross the native boundary yet";
			return false;
		}

		CollectHeaders(native.cppHeader, headers);

		const std::string call = native.cppCall + "(" + arguments.str() + ")";
		body << result << " " << function.getName().str() << "(" << parameters.str() << ")\n{\n"
			 << "\ttry {\n\t\t";
		if (native.returnType == types.Void())
			body << call << ";\n";
		else if (native.returnType == types.String())
			body << "return MakeString(" << call << ");\n";
		else
			body << "return " << call << ";\n";
		body << "\t}\n\tcatch (const NativeError& error) {\n"
			 << "\t\tbl_native_panic(error.message.c_str());\n\t}\n}\n\n";
	}

	std::ostringstream text;
	text << "#include \"backend/runtime/Runtime.h\"\n#include \"runtime/NativeRegistry.h\"\n";
	for (const std::string& header : headers)
		text << "#include " << header << "\n";
	text << "\nextern \"C\" {\n\n" << body.str() << "}\n";
	source = text.str();
	return true;
}

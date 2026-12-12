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
	// Runtime functions (bl_panic, bl_alloc, bl_str_concat, etc.) are now linked directly into the compiler binary.
	// The shim only needs to declare the extern C functions it uses.
	text << "extern \"C\" {\n";
	text << "    void bl_panic(const char* message, int line);\n";
	text << "    void bl_native_panic(const char* message);\n";
	text << "    void* bl_alloc(long long bytes);\n";
	text << "    struct BlString { long long length; char data[1]; };\n";
	text << "    BlString* bl_str_concat(const BlString* a, const BlString* b);\n";
	text << "    struct BlArray { long long length; long long capacity; void* data; };\n";
	text << "    BlArray* bl_array_new(long long length, long long elementSize);\n";
	text << "    void bl_array_push(BlArray* array, const void* element, long long elementSize);\n";
	text << "    void bl_array_pop(BlArray* array, void* out, long long elementSize);\n";
	text << "    void bl_array_insert(BlArray* array, long long index, const void* element, long long elementSize);\n";
	text << "    void bl_array_remove(BlArray* array, long long index, long long elementSize);\n";
	text << "    void bl_array_resize(BlArray* array, long long newLength, long long elementSize);\n";
	text << "    BlArray* bl_array_concat(const BlArray* a, const BlArray* b, long long elementSize);\n";
	text << "    bool bl_str_eq(const BlString* a, const BlString* b);\n";
	text << "    BlString* MakeString(const std::string& text);\n";
	
	for (const std::string& header : headers)
		text << "#include " << header << "\n";
	text << "\n" << body.str() << "}\n";
	source = text.str();
	return true;
}

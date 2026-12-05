#ifndef VALUE_H
#define VALUE_H
#include <charconv>
#include <string>
#include <variant>

inline std::string FormatFloat(double number)
{
	char buffer[64];
	auto result = std::to_chars(buffer, buffer + sizeof(buffer), number);
	std::string text(buffer, result.ptr);
	if (text.find_first_of(".enE") == std::string::npos) text += ".0";
	return text;
}

struct Value {
	std::variant<std::monostate, long long, double, bool, std::string> data;

	static Value Void() { 
		return Value{}; 
	}
	static Value Int(long long v) {
		Value r;
		r.data.emplace<long long>(v);
		return r;
	}
	static Value Float(double v) {
		Value r;
		r.data.emplace<double>(v);
		return r; 
	}
	static Value Bool(bool v) {
		Value r;
		r.data.emplace<bool>(v);
		return r; 
	}
	static Value String(std::string v) { 
		Value r;
		r.data.emplace<std::string>(std::move(v));
		return r; 
	}

	bool IsVoid() const { 
		return std::holds_alternative<std::monostate>(data); 
	}
	bool IsInt() const { 
		return std::holds_alternative<long long>(data); 
	}
	bool IsFloat() const { 
		return std::holds_alternative<double>(data); 
	}
	bool IsBool() const { 
		return std::holds_alternative<bool>(data); 
	}
	bool IsString() const { 
		return std::holds_alternative<std::string>(data); 
	}

	long long AsInt() const { 
		return std::get<long long>(data); 
	}
	double AsFloat() const { 
		return std::get<double>(data); 
	}
	bool AsBool() const {
		return std::get<bool>(data); 
	}
	const std::string& AsString() const {
		return std::get<std::string>(data); 
	}

	std::string ToString() const
	{
		if (IsInt())    
			return std::to_string(AsInt());
		if (IsFloat())  
			return FormatFloat(AsFloat());
		if (IsBool())   
			return AsBool() ? "true" : "false";
		if (IsString()) 
			return AsString();
		return "";
	}
};

#endif // !VALUE_H
#include <charconv>
#include <iostream>
#include <string>
#include "Runtime.h"
#include "runtime/Value.h"

namespace {

	std::string ReadLine()
	{
		std::string line;
		if (!std::getline(std::cin, line))
			return "";
		return line;
	}

	long long ParseInt(const std::string& s)
	{
		long long v = 0;
		std::from_chars(s.data(), s.data() + s.size(), v);
		return v;
	}

	double ParseFloat(const std::string& s)
	{
		double v = 0.0;
		std::from_chars(s.data(), s.data() + s.size(), v);
		return v;
	}

	bool ParseBool(const std::string& s)
	{
		return s == "true" || s == "1" || s == "yes" || s == "y";
	}

	void Prompt(const BlString* prompt)
	{
		std::cout << ToStd(prompt);
	}

}

extern "C" {

	void prelude__print__Int(long long x) { std::cout << x << '\n'; }
	void prelude__print__Float(double x) { std::cout << FormatFloat(x) << '\n'; }
	void prelude__print__Bool(bool x) { std::cout << (x ? "true" : "false") << '\n'; }
	void prelude__print__String(const BlString* s) { std::cout.write(s->data, s->length); std::cout << '\n'; }
	void prelude__print__() { std::cout << '\n'; }

	void prelude__write__Int(long long x) { std::cout << x; }
	void prelude__write__Float(double x) { std::cout << FormatFloat(x); }
	void prelude__write__Bool(bool x) { std::cout << (x ? "true" : "false"); }
	void prelude__write__String(const BlString* s) { std::cout.write(s->data, s->length); }

	BlString* prelude__ask__() { return MakeString(ReadLine()); }
	BlString* prelude__ask__String(const BlString* p) { Prompt(p); return MakeString(ReadLine()); }
	long long prelude__askInt__() { return ParseInt(ReadLine()); }
	long long prelude__askInt__String(const BlString* p) { Prompt(p); return ParseInt(ReadLine()); }
	double prelude__askFloat__() { return ParseFloat(ReadLine()); }
	double prelude__askFloat__String(const BlString* p) { Prompt(p); return ParseFloat(ReadLine()); }
	bool prelude__askBool__() { return ParseBool(ReadLine()); }
	bool prelude__askBool__String(const BlString* p) { Prompt(p); return ParseBool(ReadLine()); }

	BlString* prelude__toString__Int(long long x) { return MakeString(std::to_string(x)); }
	BlString* prelude__toString__Float(double x) { return MakeString(FormatFloat(x)); }
	BlString* prelude__toString__Bool(bool x) { return MakeString(x ? "true" : "false"); }
	BlString* prelude__toString__String(const BlString* s) { return const_cast<BlString*>(s); }

	long long prelude__parseInt__String(const BlString* s) { return ParseInt(ToStd(s)); }
	double prelude__parseFloat__String(const BlString* s) { return ParseFloat(ToStd(s)); }
	bool prelude__parseBool__String(const BlString* s) { return ParseBool(ToStd(s)); }

}

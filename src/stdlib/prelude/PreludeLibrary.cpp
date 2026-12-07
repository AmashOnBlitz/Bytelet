#include "PreludeLibrary.h"
#include "../../runtime/NativeLibrary.h"
#include "../../semantic/TypeTable.h"
#include "../../runtime/Value.h"

#include <charconv>
#include <iostream>
#include <string>

namespace {

    void PrintInt(long long x) {
        std::cout << x << '\n';
    }

    void PrintFloat(double x) {
        std::cout << FormatFloat(x) << '\n';
    }

    void PrintBool(bool x) {
        std::cout << (x ? "true" : "false") << '\n';
    }

    void PrintString(const std::string& s) {
        std::cout << s << '\n';
    }

    void PrintNewline() {
        std::cout << '\n';
    }

    void WriteInt(long long x) {
        std::cout << x;
    }

    void WriteFloat(double x) {
        std::cout << FormatFloat(x);
    }

    void WriteBool(bool x) {
        std::cout << (x ? "true" : "false");
    }

    void WriteString(const std::string& s) {
        std::cout << s;
    }

    std::string ReadLine() {
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "";
        }
        return line;
    }

    long long ParseInt(const std::string& s) {
        long long v = 0;
        std::from_chars(s.data(), s.data() + s.size(), v);
        return v;
    }

    double ParseFloat(const std::string& s) {
        double v = 0.0;
        std::from_chars(s.data(), s.data() + s.size(), v);
        return v;
    }

    bool ParseBool(const std::string& s) {
        if (s == "true" || s == "1" || s == "yes" || s == "y") {
            return true;
        }
        if (s == "false" || s == "0" || s == "no" || s == "n") {
            return false;
        }
        return false;
    }

    std::string AskStr() {
        return ReadLine();
    }

    std::string AskStrPrompt(const std::string& prompt) {
        std::cout << prompt;
        return ReadLine();
    }

    long long AskInt() {
        return ParseInt(ReadLine());
    }

    long long AskIntPrompt(const std::string& prompt) {
        std::cout << prompt;
        return ParseInt(ReadLine());
    }

    double AskFloat() {
        return ParseFloat(ReadLine());
    }

    double AskFloatPrompt(const std::string& prompt) {
        std::cout << prompt;
        return ParseFloat(ReadLine());
    }

    bool AskBool() {
        return ParseBool(ReadLine());
    }

    bool AskBoolPrompt(const std::string& prompt) {
        std::cout << prompt;
        return ParseBool(ReadLine());
    }

    std::string ToStringInt(long long x) {
        return std::to_string(x);
    }

    std::string ToStringFloat(double x) {
        return FormatFloat(x);
    }

    std::string ToStringBool(bool x) {
        return x ? "true" : "false";
    }

    std::string ToStringString(const std::string& s) {
        return s;
    }

}

void RegisterPreludeLibrary(NativeRegistry& registry, TypeTable& types) {
    NativeLibrary prelude(registry, types, "prelude", "<iostream>", "");

    prelude.Function("print", PrintInt);
    prelude.Function("print", PrintFloat);
    prelude.Function("print", PrintBool);
    prelude.Function("print", PrintString);
    prelude.Function("print", PrintNewline);

    prelude.Function("write", WriteInt);
    prelude.Function("write", WriteFloat);
    prelude.Function("write", WriteBool);
    prelude.Function("write", WriteString);

    prelude.Function("ask", AskStr);
    prelude.Function("ask", AskStrPrompt);
    prelude.Function("askInt", AskInt);
    prelude.Function("askInt", AskIntPrompt);
    prelude.Function("askFloat", AskFloat);
    prelude.Function("askFloat", AskFloatPrompt);
    prelude.Function("askBool", AskBool);
    prelude.Function("askBool", AskBoolPrompt);

    prelude.Function("toString", ToStringInt);
    prelude.Function("toString", ToStringFloat);
    prelude.Function("toString", ToStringBool);
    prelude.Function("toString", ToStringString);

    prelude.Function("parseInt", ParseInt);
    prelude.Function("parseFloat", ParseFloat);
    prelude.Function("parseBool", ParseBool);
}
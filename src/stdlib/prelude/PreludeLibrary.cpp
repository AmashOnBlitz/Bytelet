#include "PreludeLibrary.h"
#include "../../runtime/NativeLibrary.h"
#include "../../semantic/TypeTable.h"
#include "../../runtime/Value.h"

#include "PreludeNative.h"

void RegisterPreludeLibrary(NativeRegistry& registry, TypeTable& types) {
    NativeLibrary prelude(registry, types, "prelude", "\"stdlib/prelude/PreludeNative.h\"", "bytelite::prelude::");

    prelude.Function("print", static_cast<void(*)(long long)>(bytelite::prelude::print));
    prelude.Function("print", static_cast<void(*)(double)>(bytelite::prelude::print));
    prelude.Function("print", static_cast<void(*)(bool)>(bytelite::prelude::print));
    prelude.Function("print", static_cast<void(*)(const std::string&)>(bytelite::prelude::print));
    prelude.Function("print", static_cast<void(*)()>(bytelite::prelude::print));

    prelude.Function("write", static_cast<void(*)(long long)>(bytelite::prelude::write));
    prelude.Function("write", static_cast<void(*)(double)>(bytelite::prelude::write));
    prelude.Function("write", static_cast<void(*)(bool)>(bytelite::prelude::write));
    prelude.Function("write", static_cast<void(*)(const std::string&)>(bytelite::prelude::write));

    prelude.Function("ask", static_cast<std::string(*)()>(bytelite::prelude::ask));
    prelude.Function("ask", static_cast<std::string(*)(const std::string&)>(bytelite::prelude::ask));
    prelude.Function("askInt", static_cast<long long(*)()>(bytelite::prelude::askInt));
    prelude.Function("askInt", static_cast<long long(*)(const std::string&)>(bytelite::prelude::askInt));
    prelude.Function("askFloat", static_cast<double(*)()>(bytelite::prelude::askFloat));
    prelude.Function("askFloat", static_cast<double(*)(const std::string&)>(bytelite::prelude::askFloat));
    prelude.Function("askBool", static_cast<bool(*)()>(bytelite::prelude::askBool));
    prelude.Function("askBool", static_cast<bool(*)(const std::string&)>(bytelite::prelude::askBool));

    prelude.Function("toString", static_cast<std::string(*)(long long)>(bytelite::prelude::toString));
    prelude.Function("toString", static_cast<std::string(*)(double)>(bytelite::prelude::toString));
    prelude.Function("toString", static_cast<std::string(*)(bool)>(bytelite::prelude::toString));
    prelude.Function("toString", static_cast<std::string(*)(const std::string&)>(bytelite::prelude::toString));

    prelude.Function("parseInt", static_cast<long long(*)(const std::string&)>(bytelite::prelude::parseInt));
    prelude.Function("parseFloat", static_cast<double(*)(const std::string&)>(bytelite::prelude::parseFloat));
    prelude.Function("parseBool", static_cast<bool(*)(const std::string&)>(bytelite::prelude::parseBool));
}
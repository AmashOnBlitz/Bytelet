#include "PreludeLibrary.h"
#include "../../runtime/NativeLibrary.h"
#include "../../semantic/TypeTable.h"
#include "../../runtime/Value.h"

#include "PreludeNative.h"

void RegisterPreludeLibrary(NativeRegistry& registry, TypeTable& types) {
    NativeLibrary prelude(registry, types, "prelude", "\"stdlib/prelude/PreludeNative.h\"", "bytelet::prelude::");

    prelude.Function("print", static_cast<void(*)(long long)>(bytelet::prelude::print));
    prelude.Function("print", static_cast<void(*)(double)>(bytelet::prelude::print));
    prelude.Function("print", static_cast<void(*)(bool)>(bytelet::prelude::print));
    prelude.Function("print", static_cast<void(*)(const std::string&)>(bytelet::prelude::print));
    prelude.Function("print", static_cast<void(*)()>(bytelet::prelude::print));

    prelude.Function("write", static_cast<void(*)(long long)>(bytelet::prelude::write));
    prelude.Function("write", static_cast<void(*)(double)>(bytelet::prelude::write));
    prelude.Function("write", static_cast<void(*)(bool)>(bytelet::prelude::write));
    prelude.Function("write", static_cast<void(*)(const std::string&)>(bytelet::prelude::write));

    prelude.Function("ask", static_cast<std::string(*)()>(bytelet::prelude::ask));
    prelude.Function("ask", static_cast<std::string(*)(const std::string&)>(bytelet::prelude::ask));
    prelude.Function("askInt", static_cast<long long(*)()>(bytelet::prelude::askInt));
    prelude.Function("askInt", static_cast<long long(*)(const std::string&)>(bytelet::prelude::askInt));
    prelude.Function("askFloat", static_cast<double(*)()>(bytelet::prelude::askFloat));
    prelude.Function("askFloat", static_cast<double(*)(const std::string&)>(bytelet::prelude::askFloat));
    prelude.Function("askBool", static_cast<bool(*)()>(bytelet::prelude::askBool));
    prelude.Function("askBool", static_cast<bool(*)(const std::string&)>(bytelet::prelude::askBool));

    prelude.Function("toString", static_cast<std::string(*)(long long)>(bytelet::prelude::toString));
    prelude.Function("toString", static_cast<std::string(*)(double)>(bytelet::prelude::toString));
    prelude.Function("toString", static_cast<std::string(*)(bool)>(bytelet::prelude::toString));
    prelude.Function("toString", static_cast<std::string(*)(const std::string&)>(bytelet::prelude::toString));

    prelude.Function("parseInt", static_cast<long long(*)(const std::string&)>(bytelet::prelude::parseInt));
    prelude.Function("parseFloat", static_cast<double(*)(const std::string&)>(bytelet::prelude::parseFloat));
    prelude.Function("parseBool", static_cast<bool(*)(const std::string&)>(bytelet::prelude::parseBool));
}
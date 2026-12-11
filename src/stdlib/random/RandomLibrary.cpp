#include "RandomLibrary.h"
#include "runtime/NativeLibrary.h"
#include "semantic/TypeTable.h"
#include "runtime/Value.h"

#include "RandomNative.h"

void RegisterRandomLibrary(NativeRegistry& registry, TypeTable& types) {
    using bytelite::random::Generator;
    NativeLibrary random(registry, types, "random", "\"stdlib/random/RandomNative.h\"", "bytelite::random::");

    auto genClass = random.Class<Generator>("Generator");
    genClass.Constructor<>();
    genClass.Constructor<long long>();
    genClass.Method("seed", &Generator::reseed);
    genClass.Method("nextInt", &Generator::nextIntMax);
    genClass.Method("nextInt", &Generator::nextIntRange);
    genClass.Method("nextFloat", &Generator::nextFloat0);
    genClass.Method("nextFloat", &Generator::nextFloatMax);
    genClass.Method("nextFloat", &Generator::nextFloatRange);
    genClass.Method("nextBool", &Generator::nextBool0);
    genClass.Method("nextBool", &Generator::nextBoolP);
    random.Function("seed", static_cast<void(*)(long long)>(bytelite::random::seed));
    random.Function("randInt", static_cast<long long(*)(long long)>(bytelite::random::randInt));
    random.Function("randInt", static_cast<long long(*)(long long, long long)>(bytelite::random::randInt));
    random.Function("randFloat", static_cast<double(*)()>(bytelite::random::randFloat));
    random.Function("randFloat", static_cast<double(*)(double)>(bytelite::random::randFloat));
    random.Function("randFloat", static_cast<double(*)(double, double)>(bytelite::random::randFloat));
    random.Function("randBool", static_cast<bool(*)()>(bytelite::random::randBool));
    random.Function("randBool", static_cast<bool(*)(double)>(bytelite::random::randBool));
}
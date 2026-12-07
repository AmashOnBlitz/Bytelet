#include "RandomLibrary.h"
#include "runtime/NativeLibrary.h"
#include "semantic/TypeTable.h"
#include "runtime/Value.h"

#include <random>

namespace {

    class Generator {
    public:
        Generator() : mGen(mDevice()) {}

        Generator(long long seed) : mGen(static_cast<std::uint64_t>(seed)) {}

        void reseed(long long s) {
            mGen.seed(static_cast<std::uint64_t>(s));
        }

        long long nextIntMax(long long max) {
            if (max <= 0) {
                return 0;
            }
            std::uniform_int_distribution<long long> dist(0, max - 1);
            return dist(mGen);
        }

        long long nextIntRange(long long min, long long max) {
            if (max <= min) {
                return min;
            }
            std::uniform_int_distribution<long long> dist(min, max - 1);
            return dist(mGen);
        }

        double nextFloat0() {
            std::uniform_real_distribution<double> dist(0.0, 1.0);
            return dist(mGen);
        }

        double nextFloatMax(double max) {
            std::uniform_real_distribution<double> dist(0.0, max);
            return dist(mGen);
        }

        double nextFloatRange(double min, double max) {
            std::uniform_real_distribution<double> dist(min, max);
            return dist(mGen);
        }

        bool nextBool0() {
            std::bernoulli_distribution dist(0.5);
            return dist(mGen);
        }

        bool nextBoolP(double p) {
            std::bernoulli_distribution dist(p);
            return dist(mGen);
        }

    private:
        std::random_device mDevice;
        std::mt19937_64 mGen;
    };

    Generator& DefaultGen() {
        static Generator g;
        return g;
    }

    void SeedInt(long long s) {
        DefaultGen().reseed(s);
    }

    long long RandIntMax(long long max) {
        return DefaultGen().nextIntMax(max);
    }

    long long RandIntRange(long long min, long long max) {
        return DefaultGen().nextIntRange(min, max);
    }

    double RandFloat0() {
        return DefaultGen().nextFloat0();
    }

    double RandFloatMax(double max) {
        return DefaultGen().nextFloatMax(max);
    }

    double RandFloatRange(double min, double max) {
        return DefaultGen().nextFloatRange(min, max);
    }

    bool RandBool0() {
        return DefaultGen().nextBool0();
    }

    bool RandBoolP(double p) {
        return DefaultGen().nextBoolP(p);
    }

}

void RegisterRandomLibrary(NativeRegistry& registry, TypeTable& types) {
    NativeLibrary random(registry, types, "random", "<random>", "");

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
    random.Function("seed", SeedInt);
    random.Function("randInt", RandIntMax);
    random.Function("randInt", RandIntRange);
    random.Function("randFloat", RandFloat0);
    random.Function("randFloat", RandFloatMax);
    random.Function("randFloat", RandFloatRange);
    random.Function("randBool", RandBool0);
    random.Function("randBool", RandBoolP);
}
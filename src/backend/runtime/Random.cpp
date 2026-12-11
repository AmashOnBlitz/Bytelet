#include <cstdint>
#include <random>
#include "Runtime.h"

namespace {
	class Generator {
	public:
		Generator() : mGen(mDevice()) {}

		void reseed(long long s)
		{
			mGen.seed(static_cast<std::uint64_t>(s));
		}

		long long nextIntRange(long long min, long long max)
		{
			if (max <= min)
				return min;
			std::uniform_int_distribution<long long> dist(min, max - 1);
			return dist(mGen);
		}

		double nextFloatRange(double min, double max)
		{
			std::uniform_real_distribution<double> dist(min, max);
			return dist(mGen);
		}

		bool nextBoolP(double p)
		{
			std::bernoulli_distribution dist(p);
			return dist(mGen);
		}

	private:
		std::random_device mDevice;
		std::mt19937_64 mGen;
	};

	Generator& DefaultGen()
	{
		static Generator g;
		return g;
	}

}

extern "C" {

	void random__seed__Int(long long s) { DefaultGen().reseed(s); }

	long long random__randInt__Int(long long max)
	{
		if (max <= 0)
			return 0;
		return DefaultGen().nextIntRange(0, max);
	}

	long long random__randInt__Int_Int(long long min, long long max) { return DefaultGen().nextIntRange(min, max); }
	double random__randFloat__() { return DefaultGen().nextFloatRange(0.0, 1.0); }
	double random__randFloat__Float(double max) { return DefaultGen().nextFloatRange(0.0, max); }
	double random__randFloat__Float_Float(double min, double max) { return DefaultGen().nextFloatRange(min, max); }
	bool random__randBool__() { return DefaultGen().nextBoolP(0.5); }
	bool random__randBool__Float(double p) { return DefaultGen().nextBoolP(p); }

}

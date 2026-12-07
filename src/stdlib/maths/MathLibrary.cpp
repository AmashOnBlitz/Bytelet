#include "MathLibrary.h"
#include <cmath>
#include <limits>
#include <numbers>
#include <numeric>
#include "../../runtime/NativeLibrary.h"
#include "../../semantic/TypeTable.h"
#include "../../runtime/Value.h"
#include "../../runtime/NativeRegistry.h"

namespace bytelet::math {

	long long Abs(long long x) {
		if (x == std::numeric_limits<long long>::min())
			throw NativeError{ "abs: integer overflow" };
		return x < 0 ? -x : x;
	}

	double Abs(double x) {
		return std::fabs(x);
	}

	long long RoundToInt(double x) {
		if (std::isnan(x) || std::isinf(x))
			throw NativeError{ "roundToInt: argument must be finite" };
		double r = std::round(x);
		if (r < static_cast<double>(std::numeric_limits<long long>::min()) ||
			r > static_cast<double>(std::numeric_limits<long long>::max()))
			throw NativeError{ "roundToInt: result out of range" };
		return static_cast<long long>(r);
	}

	long long RintToInt(double x) {
		if (std::isnan(x) || std::isinf(x))
			throw NativeError{ "rintToInt: argument must be finite" };
		double r = std::rint(x);
		if (r < static_cast<double>(std::numeric_limits<long long>::min()) ||
			r > static_cast<double>(std::numeric_limits<long long>::max()))
			throw NativeError{ "rintToInt: result out of range" };
		return static_cast<long long>(r);
	}

	double Ldexp(double x, long long exp) {
		if (exp < std::numeric_limits<int>::min() ||
			exp > std::numeric_limits<int>::max())
			throw NativeError{ "ldexp: exponent out of range" };
		return std::ldexp(x, static_cast<int>(exp));
	}

	long long Clamp(long long x, long long lo, long long hi) {
		if (lo > hi)
			throw NativeError{ "clamp: low > high" };
		return x < lo ? lo : (x > hi ? hi : x);
	}

	double Clamp(double x, double lo, double hi) {
		if (lo > hi)
			throw NativeError{ "clamp: low > high" };
		return x < lo ? lo : (x > hi ? hi : x);
	}

	long long Min(long long a, long long b) { return a < b ? a : b; }
	long long Max(long long a, long long b) { return a > b ? a : b; }
	double Min(double a, double b) { return std::fmin(a, b); }
	double Max(double a, double b) { return std::fmax(a, b); }

}  // namespace bytelet::math

namespace {

	long long GcdInt(long long a, long long b) {
		if (a == 0 && b == 0) return 0;
		long long aa = a < 0 ? -a : a;
		long long bb = b < 0 ? -b : b;
		return std::gcd<long long, long long>(aa, bb);
	}

	long long LcmInt(long long a, long long b) {
		if (a == 0 || b == 0) return 0;
		long long aa = a < 0 ? -a : a;
		long long bb = b < 0 ? -b : b;
		return (aa / std::gcd<long long, long long>(aa, bb)) * bb;
	}

	long long FactorialInt(long long n) {
		if (n < 0) throw NativeError{ "factorial: argument must be non-negative" };
		if (n > 20) throw NativeError{ "factorial: argument too large (max 20)" };
		long long result = 1;
		for (long long i = 2; i <= n; ++i) result *= i;
		return result;
	}

	long long MidpointInt(long long a, long long b) {
		return std::midpoint<long long>(a, b);
	}

	double MidpointFloat(double a, double b) {
		return std::midpoint<double>(a, b);
	}

	double LerpFloat(double a, double b, double t) {
		return std::lerp(a, b, t);
	}

	double DegToRad(double degrees) {
		return degrees * (std::numbers::pi_v<double> / 180.0);
	}

	double RadToDeg(double radians) {
		return radians * (180.0 / std::numbers::pi_v<double>);
	}

}

void RegisterMathLibrary(NativeRegistry& registry, TypeTable& types) {
	NativeLibrary math(registry, types, "math", "<cmath>", "std::");
	const Type* F = types.Float();

	math.Constant("pi", F, Value::Float(std::numbers::pi_v<double>), "std::numbers::pi");
	math.Constant("e", F, Value::Float(std::numbers::e_v<double>), "std::numbers::e");
	math.Constant("tau", F, Value::Float(2.0 * std::numbers::pi_v<double>), "(2.0 * std::numbers::pi)");
	math.Constant("phi", F, Value::Float(std::numbers::phi_v<double>), "std::numbers::phi");
	math.Constant("sqrt2", F, Value::Float(std::numbers::sqrt2_v<double>), "std::numbers::sqrt2");
	math.Constant("sqrt3", F, Value::Float(std::numbers::sqrt3_v<double>), "std::numbers::sqrt3");
	math.Constant("inv_sqrt3", F, Value::Float(std::numbers::inv_sqrt3_v<double>), "std::numbers::inv_sqrt3");
	math.Constant("inv_pi", F, Value::Float(std::numbers::inv_pi_v<double>), "std::numbers::inv_pi");
	math.Constant("inv_sqrtpi", F, Value::Float(std::numbers::inv_sqrtpi_v<double>), "std::numbers::inv_sqrtpi");
	math.Constant("ln2", F, Value::Float(std::numbers::ln2_v<double>), "std::numbers::ln2");
	math.Constant("ln10", F, Value::Float(std::numbers::ln10_v<double>), "std::numbers::ln10");
	math.Constant("log2e", F, Value::Float(std::numbers::log2e_v<double>), "std::numbers::log2e");
	math.Constant("log10e", F, Value::Float(std::numbers::log10e_v<double>), "std::numbers::log10e");
	math.Constant("egamma", F, Value::Float(std::numbers::egamma_v<double>), "std::numbers::egamma");
	math.Constant("inf", F, Value::Float(std::numeric_limits<double>::infinity()), "std::numeric_limits<double>::infinity()");
	math.Constant("nan", F, Value::Float(std::numeric_limits<double>::quiet_NaN()), "std::numeric_limits<double>::quiet_NaN()");

	math.Function("sin", static_cast<double(*)(double)>(std::sin));
	math.Function("cos", static_cast<double(*)(double)>(std::cos));
	math.Function("tan", static_cast<double(*)(double)>(std::tan));
	math.Function("asin", static_cast<double(*)(double)>(std::asin));
	math.Function("acos", static_cast<double(*)(double)>(std::acos));
	math.Function("atan", static_cast<double(*)(double)>(std::atan));
	math.Function("atan2", static_cast<double(*)(double, double)>(std::atan2));

	math.Function("sinh", static_cast<double(*)(double)>(std::sinh));
	math.Function("cosh", static_cast<double(*)(double)>(std::cosh));
	math.Function("tanh", static_cast<double(*)(double)>(std::tanh));
	math.Function("asinh", static_cast<double(*)(double)>(std::asinh));
	math.Function("acosh", static_cast<double(*)(double)>(std::acosh));
	math.Function("atanh", static_cast<double(*)(double)>(std::atanh));

	math.Function("pow", static_cast<double(*)(double, double)>(std::pow));
	math.Function("sqrt", static_cast<double(*)(double)>(std::sqrt));
	math.Function("cbrt", static_cast<double(*)(double)>(std::cbrt));
	math.Function("exp", static_cast<double(*)(double)>(std::exp));
	math.Function("exp2", static_cast<double(*)(double)>(std::exp2));
	math.Function("expm1", static_cast<double(*)(double)>(std::expm1));
	math.Function("log", static_cast<double(*)(double)>(std::log));
	math.Function("log2", static_cast<double(*)(double)>(std::log2));
	math.Function("log10", static_cast<double(*)(double)>(std::log10));
	math.Function("log1p", static_cast<double(*)(double)>(std::log1p));
	math.Function("hypot", static_cast<double(*)(double, double)>(std::hypot));
	math.Function("hypot3", static_cast<double(*)(double, double, double)>(std::hypot));

	math.Function("ceil", static_cast<double(*)(double)>(std::ceil));
	math.Function("floor", static_cast<double(*)(double)>(std::floor));
	math.Function("trunc", static_cast<double(*)(double)>(std::trunc));
	math.Function("round", static_cast<double(*)(double)>(std::round));
	math.Function("nearbyint", static_cast<double(*)(double)>(std::nearbyint));
	math.Function("rint", static_cast<double(*)(double)>(std::rint));
	math.FunctionAs("roundToInt", "bytelet::math::RoundToInt", bytelet::math::RoundToInt);
	math.FunctionAs("rintToInt", "bytelet::math::RintToInt", bytelet::math::RintToInt);
	math.FunctionAs("llround", "bytelet::math::RoundToInt", bytelet::math::RoundToInt);
	math.FunctionAs("llrint", "bytelet::math::RintToInt", bytelet::math::RintToInt);

	math.Function("fabs", static_cast<double(*)(double)>(std::fabs));
	math.Function("fmod", static_cast<double(*)(double, double)>(std::fmod));
	math.Function("remainder", static_cast<double(*)(double, double)>(std::remainder));
	math.Function("fma", static_cast<double(*)(double, double, double)>(std::fma));
	math.Function("fmin", static_cast<double(*)(double, double)>(std::fmin));
	math.Function("fmax", static_cast<double(*)(double, double)>(std::fmax));
	math.Function("fdim", static_cast<double(*)(double, double)>(std::fdim));
	math.Function("copysign", static_cast<double(*)(double, double)>(std::copysign));
	math.Function("nextafter", static_cast<double(*)(double, double)>(std::nextafter));
	math.FunctionAs("ldexp", "bytelet::math::Ldexp", bytelet::math::Ldexp);
	math.Function("scalbn", static_cast<double(*)(double, int)>(std::scalbn));

	math.Function("isnan", static_cast<bool(*)(double)>(std::isnan));
	math.Function("isinf", static_cast<bool(*)(double)>(std::isinf));
	math.Function("isfinite", static_cast<bool(*)(double)>(std::isfinite));
	math.Function("isnormal", static_cast<bool(*)(double)>(std::isnormal));
	math.Function("signbit", static_cast<bool(*)(double)>(std::signbit));

	math.Function("erf", static_cast<double(*)(double)>(std::erf));
	math.Function("erfc", static_cast<double(*)(double)>(std::erfc));
	math.Function("tgamma", static_cast<double(*)(double)>(std::tgamma));
	math.Function("lgamma", static_cast<double(*)(double)>(std::lgamma));

	math.FunctionAs("abs", "bytelet::math::Abs", static_cast<long long(*)(long long)>(bytelet::math::Abs));
	math.Function("gcd", GcdInt);
	math.Function("lcm", LcmInt);
	math.Function("factorial", FactorialInt);
	math.FunctionAs("clamp", "bytelet::math::Clamp", static_cast<long long(*)(long long, long long, long long)>(bytelet::math::Clamp));
	math.FunctionAs("min", "bytelet::math::Min", static_cast<long long(*)(long long, long long)>(bytelet::math::Min));
	math.FunctionAs("max", "bytelet::math::Max", static_cast<long long(*)(long long, long long)>(bytelet::math::Max));
	math.Function("midpoint", MidpointInt);

	math.FunctionAs("abs", "bytelet::math::Abs", static_cast<double(*)(double)>(bytelet::math::Abs));
	math.FunctionAs("min", "bytelet::math::Min", static_cast<double(*)(double, double)>(bytelet::math::Min));
	math.FunctionAs("max", "bytelet::math::Max", static_cast<double(*)(double, double)>(bytelet::math::Max));
	math.FunctionAs("clamp", "bytelet::math::Clamp", static_cast<double(*)(double, double, double)>(bytelet::math::Clamp));
	math.Function("midpoint", MidpointFloat);

	math.Function("lerp", LerpFloat);
	math.Function("deg_to_rad", DegToRad);
	math.Function("rad_to_deg", RadToDeg);
}
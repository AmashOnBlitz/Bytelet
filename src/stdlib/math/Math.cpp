#include "MathNatives.h"
#include <cmath>
#include <cstdlib>
#include <limits>
#include <numbers>
#include "MathChecked.h"

void RegisterMathLibrary(NativeRegistry& registry, TypeTable& types)
{
	NativeLibrary math(registry, types, "math", "<cmath>", "std::");

	using Unary = double(*)(double);
	using Binary = double(*)(double, double);
	using Ternary = double(*)(double, double, double);
	using Test = bool(*)(double);

	math.Function("sin", static_cast<Unary>(&std::sin));
	math.Function("cos", static_cast<Unary>(&std::cos));
	math.Function("tan", static_cast<Unary>(&std::tan));
	math.Function("asin", static_cast<Unary>(&std::asin));
	math.Function("acos", static_cast<Unary>(&std::acos));
	math.Function("atan", static_cast<Unary>(&std::atan));
	math.Function("atan2", static_cast<Binary>(&std::atan2));

	math.Function("sinh", static_cast<Unary>(&std::sinh));
	math.Function("cosh", static_cast<Unary>(&std::cosh));
	math.Function("tanh", static_cast<Unary>(&std::tanh));
	math.Function("asinh", static_cast<Unary>(&std::asinh));
	math.Function("acosh", static_cast<Unary>(&std::acosh));
	math.Function("atanh", static_cast<Unary>(&std::atanh));

	math.Function("exp", static_cast<Unary>(&std::exp));
	math.Function("exp2", static_cast<Unary>(&std::exp2));
	math.Function("expm1", static_cast<Unary>(&std::expm1));
	math.Function("log", static_cast<Unary>(&std::log));
	math.Function("log10", static_cast<Unary>(&std::log10));
	math.Function("log2", static_cast<Unary>(&std::log2));
	math.Function("log1p", static_cast<Unary>(&std::log1p));
	math.Function("logb", static_cast<Unary>(&std::logb));
	math.Function("ilogb", static_cast<int(*)(double)>(&std::ilogb));

	math.Function("pow", static_cast<Binary>(&std::pow));
	math.Function("sqrt", static_cast<Unary>(&std::sqrt));
	math.Function("cbrt", static_cast<Unary>(&std::cbrt));
	math.Function("hypot", static_cast<Binary>(&std::hypot));

	math.Function("erf", static_cast<Unary>(&std::erf));
	math.Function("erfc", static_cast<Unary>(&std::erfc));
	math.Function("tgamma", static_cast<Unary>(&std::tgamma));
	math.Function("lgamma", static_cast<Unary>(&std::lgamma));

	math.Function("floor", static_cast<Unary>(&std::floor));
	math.Function("ceil", static_cast<Unary>(&std::ceil));
	math.Function("round", static_cast<Unary>(&std::round));
	math.Function("trunc", static_cast<Unary>(&std::trunc));
	math.Function("rint", static_cast<Unary>(&std::rint));
	math.Function("nearbyint", static_cast<Unary>(&std::nearbyint));
	math.Function("fmod", static_cast<Binary>(&std::fmod));
	math.Function("remainder", static_cast<Binary>(&std::remainder));

	math.Function("copysign", static_cast<Binary>(&std::copysign));
	math.Function("nextafter", static_cast<Binary>(&std::nextafter));

	math.Function("fdim", static_cast<Binary>(&std::fdim));
	math.Function("fmax", static_cast<Binary>(&std::fmax));
	math.Function("fmin", static_cast<Binary>(&std::fmin));
	math.Function("fabs", static_cast<Unary>(&std::fabs));
	math.Function("abs", static_cast<Unary>(&std::abs));
	math.Function("fma", static_cast<Ternary>(&std::fma));
	math.Function("lerp", static_cast<Ternary>(&std::lerp));

	math.Function("isfinite", static_cast<Test>(&std::isfinite));
	math.Function("isinf", static_cast<Test>(&std::isinf));
	math.Function("isnan", static_cast<Test>(&std::isnan));
	math.Function("isnormal", static_cast<Test>(&std::isnormal));
	math.Function("signbit", static_cast<Test>(&std::signbit));

	NativeLibrary checked(registry, types, "math", "\"bytelet/math.h\"", "bytelet::math::");

	checked.FunctionAs("abs", "Abs", &bytelet::math::Abs);
	checked.FunctionAs("roundToInt", "RoundToInt", &bytelet::math::RoundToInt);
	checked.FunctionAs("rintToInt", "RintToInt", &bytelet::math::RintToInt);
	checked.FunctionAs("ldexp", "Ldexp", &bytelet::math::Ldexp);
	checked.FunctionAs("sign", "Sign", &bytelet::math::Sign);
	checked.FunctionAs("radians", "Radians", &bytelet::math::Radians);
	checked.FunctionAs("degrees", "Degrees", &bytelet::math::Degrees);
	checked.FunctionAs("min", "Min<long long>", &bytelet::math::Min<long long>);
	checked.FunctionAs("max", "Max<long long>", &bytelet::math::Max<long long>);
	checked.FunctionAs("min", "Min<double>", &bytelet::math::Min<double>);
	checked.FunctionAs("max", "Max<double>", &bytelet::math::Max<double>);
	checked.FunctionAs("clamp", "Clamp<long long>", &bytelet::math::Clamp<long long>);
	checked.FunctionAs("clamp", "Clamp<double>", &bytelet::math::Clamp<double>);

	auto number = [&](const char* name, double value, const char* cppExpr, const char* header) {
		math.Constant(name, types.Float(), Value::Float(value), cppExpr, header);
	};

	number("pi", std::numbers::pi, "std::numbers::pi", "<numbers>");
	number("e", std::numbers::e, "std::numbers::e", "<numbers>");
	number("tau", 2.0 * std::numbers::pi, "(2.0 * std::numbers::pi)", "<numbers>");
	number("sqrt2", std::numbers::sqrt2, "std::numbers::sqrt2", "<numbers>");
	number("sqrt3", std::numbers::sqrt3, "std::numbers::sqrt3", "<numbers>");
	number("ln2", std::numbers::ln2, "std::numbers::ln2", "<numbers>");
	number("ln10", std::numbers::ln10, "std::numbers::ln10", "<numbers>");
	number("log2e", std::numbers::log2e, "std::numbers::log2e", "<numbers>");
	number("log10e", std::numbers::log10e, "std::numbers::log10e", "<numbers>");
	number("inv_pi", std::numbers::inv_pi, "std::numbers::inv_pi", "<numbers>");
	number("phi", std::numbers::phi, "std::numbers::phi", "<numbers>");
	number("egamma", std::numbers::egamma, "std::numbers::egamma", "<numbers>");

	number("inf", std::numeric_limits<double>::infinity(), "std::numeric_limits<double>::infinity()", "<limits>");
	number("nan", std::numeric_limits<double>::quiet_NaN(), "std::numeric_limits<double>::quiet_NaN()", "<limits>");
	number("epsilon", std::numeric_limits<double>::epsilon(), "std::numeric_limits<double>::epsilon()", "<limits>");
	number("float_max", std::numeric_limits<double>::max(), "std::numeric_limits<double>::max()", "<limits>");

	math.Constant("int_max", types.Int(), Value::Int(std::numeric_limits<long long>::max()),
				  "std::numeric_limits<long long>::max()", "<limits>");
	math.Constant("int_min", types.Int(), Value::Int(std::numeric_limits<long long>::min()),
				  "std::numeric_limits<long long>::min()", "<limits>");
}
#ifndef MATHCHECKED_H
#define MATHCHECKED_H
#include <climits>
#include <cmath>
#include <numbers>
#include "../../runtime/NativeRegistry.h"

namespace bytelet::math {

	inline long long Abs(long long value)
	{
		if (value == LLONG_MIN) 
			throw NativeError{ "abs: result does not fit in Int" };
		return value < 0 ? -value : value;
	}

	inline long long RoundToInt(double value)
	{
		if (!std::isfinite(value) ||
			value >= 9223372036854775808.0 ||
			value < -9223372036854775808.0)
			throw NativeError{ "round: value does not fit in Int" };
		return std::llround(value);
	}

	inline long long RintToInt(double value)
	{
		if (!std::isfinite(value) ||
			value >= 9223372036854775808.0 ||
			value < -9223372036854775808.0
			)
			throw NativeError{ "rint: value does not fit in Int" };
		return std::llrint(value);
	}

	inline double Ldexp(double value, long long exponent)
	{
		if (exponent > INT_MAX) exponent = INT_MAX;
		if (exponent < INT_MIN) exponent = INT_MIN;
		return std::ldexp(value, static_cast<int>(exponent));
	}

	template <class T> T Min(T a, T b) {
		return b < a ? b : a;
	}
	template <class T> T Max(T a, T b) {
		return a < b ? b : a;
	}

	template <class T> T Clamp(T value, T low, T high)
	{
		if (high < low) throw NativeError{ "clamp: min is greater than max" };
		return value < low ? low : (high < value ? high : value);
	}

	inline long long Sign(long long value) {
		return value > 0 ? 1 : (value < 0 ? -1 : 0);
	}
	inline double Radians(double degrees) {
		return degrees * (std::numbers::pi / 180.0);
	}
	inline double Degrees(double radians) {
		return radians * (180.0 / std::numbers::pi);
	}

}  // namespace bytelet::math

#endif // !MATHCHECKED_H
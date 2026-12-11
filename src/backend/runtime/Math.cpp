#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include "Runtime.h"

#define BL_MATH1(name) double math__##name##__Float(double x) { return std::name(x); }
#define BL_MATH2(name) double math__##name##__Float_Float(double x, double y) { return std::name(x, y); }
#define BL_MATHB(name) bool math__##name##__Float(double x) { return std::name(x); }

extern "C" {

	BL_MATH1(sin) BL_MATH1(cos) BL_MATH1(tan)
	BL_MATH1(asin) BL_MATH1(acos) BL_MATH1(atan)
	BL_MATH1(sinh) BL_MATH1(cosh) BL_MATH1(tanh)
	BL_MATH1(asinh) BL_MATH1(acosh) BL_MATH1(atanh)
	BL_MATH1(sqrt) BL_MATH1(cbrt)
	BL_MATH1(exp) BL_MATH1(exp2) BL_MATH1(expm1)
	BL_MATH1(log) BL_MATH1(log2) BL_MATH1(log10) BL_MATH1(log1p)
	BL_MATH1(ceil) BL_MATH1(floor) BL_MATH1(trunc)
	BL_MATH1(round) BL_MATH1(nearbyint) BL_MATH1(rint)
	BL_MATH1(fabs)
	BL_MATH1(erf) BL_MATH1(erfc) BL_MATH1(tgamma) BL_MATH1(lgamma)

	BL_MATH2(atan2) BL_MATH2(pow) BL_MATH2(hypot)
	BL_MATH2(fmod) BL_MATH2(remainder)
	BL_MATH2(fmin) BL_MATH2(fmax) BL_MATH2(fdim)
	BL_MATH2(copysign) BL_MATH2(nextafter)

	BL_MATHB(isnan) BL_MATHB(isinf) BL_MATHB(isfinite) BL_MATHB(isnormal) BL_MATHB(signbit)

	double math__hypot3__Float_Float_Float(double x, double y, double z) { return std::hypot(x, y, z); }
	double math__fma__Float_Float_Float(double x, double y, double z) { return std::fma(x, y, z); }
	double math__scalbn__Float_Int(double x, long long n) { return std::scalbn(x, static_cast<int>(n)); }

	long long math__roundToInt__Float(double x)
	{
		if (std::isnan(x) || std::isinf(x))
			bl_native_panic("roundToInt: argument must be finite");
		double r = std::round(x);
		if (r < static_cast<double>(std::numeric_limits<long long>::min()) ||
			r > static_cast<double>(std::numeric_limits<long long>::max()))
			bl_native_panic("roundToInt: result out of range");
		return static_cast<long long>(r);
	}

	long long math__rintToInt__Float(double x)
	{
		if (std::isnan(x) || std::isinf(x))
			bl_native_panic("rintToInt: argument must be finite");
		double r = std::rint(x);
		if (r < static_cast<double>(std::numeric_limits<long long>::min()) ||
			r > static_cast<double>(std::numeric_limits<long long>::max()))
			bl_native_panic("rintToInt: result out of range");
		return static_cast<long long>(r);
	}

	long long math__llround__Float(double x) { return math__roundToInt__Float(x); }
	long long math__llrint__Float(double x) { return math__rintToInt__Float(x); }

	double math__ldexp__Float_Int(double x, long long n)
	{
		if (n < std::numeric_limits<int>::min() || n > std::numeric_limits<int>::max())
			bl_native_panic("ldexp: exponent out of range");
		return std::ldexp(x, static_cast<int>(n));
	}

	long long math__abs__Int(long long x)
	{
		if (x == std::numeric_limits<long long>::min())
			bl_native_panic("abs: integer overflow");
		return x < 0 ? -x : x;
	}

	double math__abs__Float(double x) { return std::fabs(x); }

	long long math__gcd__Int_Int(long long a, long long b)
	{
		if (a == 0 && b == 0)
			return 0;
		long long aa = a < 0 ? -a : a;
		long long bb = b < 0 ? -b : b;
		return std::gcd<long long, long long>(aa, bb);
	}

	long long math__lcm__Int_Int(long long a, long long b)
	{
		if (a == 0 || b == 0)
			return 0;
		long long aa = a < 0 ? -a : a;
		long long bb = b < 0 ? -b : b;
		return (aa / std::gcd<long long, long long>(aa, bb)) * bb;
	}

	long long math__factorial__Int(long long n)
	{
		if (n < 0)
			bl_native_panic("factorial: argument must be non-negative");
		if (n > 20)
			bl_native_panic("factorial: argument too large (max 20)");
		long long result = 1;
		for (long long i = 2; i <= n; ++i)
			result *= i;
		return result;
	}

	long long math__clamp__Int_Int_Int(long long x, long long lo, long long hi)
	{
		if (lo > hi)
			bl_native_panic("clamp: low > high");
		return x < lo ? lo : (x > hi ? hi : x);
	}

	double math__clamp__Float_Float_Float(double x, double lo, double hi)
	{
		if (lo > hi)
			bl_native_panic("clamp: low > high");
		return x < lo ? lo : (x > hi ? hi : x);
	}

	long long math__min__Int_Int(long long a, long long b) { return a < b ? a : b; }
	long long math__max__Int_Int(long long a, long long b) { return a > b ? a : b; }
	double math__min__Float_Float(double a, double b) { return std::fmin(a, b); }
	double math__max__Float_Float(double a, double b) { return std::fmax(a, b); }

	long long math__midpoint__Int_Int(long long a, long long b) { return std::midpoint<long long>(a, b); }
	double math__midpoint__Float_Float(double a, double b) { return std::midpoint<double>(a, b); }
	double math__lerp__Float_Float_Float(double a, double b, double t) { return std::lerp(a, b, t); }
	double math__deg_to_rad__Float(double d) { return d * (3.14159265358979323846 / 180.0); }
	double math__rad_to_deg__Float(double r) { return r * (180.0 / 3.14159265358979323846); }

}

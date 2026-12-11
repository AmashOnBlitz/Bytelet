#include <cstdio>
#include <cstdlib>
#include "runtime/Value.h"

extern "C" {

	[[noreturn]]
	void bl_panic(const char* message, int line)
	{
		std::fflush(stdout);
		std::fprintf(stderr, "runtime error: %s (line %d)\n", message, line);
		std::exit(70);
	}

	void prelude__print__Int(long long x)
	{
		std::printf("%lld\n", x);
	}

	void prelude__print__Float(double x)
	{
		std::puts(FormatFloat(x).c_str());
	}

	void prelude__print__Bool(bool x)
	{
		std::puts(x ? "true" : "false");
	}

	void prelude__print__()
	{
		std::putchar('\n');
	}

	void prelude__write__Int(long long x)
	{
		std::printf("%lld", x);
	}

	void prelude__write__Float(double x)
	{
		std::fputs(FormatFloat(x).c_str(), stdout);
	}

	void prelude__write__Bool(bool x)
	{
		std::fputs(x ? "true" : "false", stdout);
	}

}

#ifndef BL_RUNTIME_H
#define BL_RUNTIME_H
#include <string>

struct BlString {
	long long length;
	char data[1];
};

struct BlArray {
	long long length;
	void* data;
};

extern "C" {
	extern int bl_line;

	[[noreturn]] void bl_panic(const char* message, int line);
	[[noreturn]] void bl_native_panic(const char* message);
	void* bl_alloc(long long bytes);

	BlString* bl_str_concat(const BlString* a, const BlString* b);
	bool bl_str_eq(const BlString* a, const BlString* b);

	BlArray* bl_array_new(long long length, long long elementSize);
}

BlString* MakeString(const std::string& text);

inline std::string ToStd(const BlString* text)
{
	return std::string(text->data, static_cast<std::size_t>(text->length));
}

#endif // !BL_RUNTIME_H

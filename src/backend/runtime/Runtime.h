#ifndef BL_RUNTIME_H
#define BL_RUNTIME_H
#include <string>

struct BlString {
	long long length;
	char data[1];
};

struct BlArray {
	long long length;
	long long capacity;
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
	void bl_array_reserve(BlArray* array, long long capacity, long long elementSize);
	void bl_array_push(BlArray* array, const void* element, long long elementSize);
	void bl_array_pop(BlArray* array, void* out, long long elementSize);
	void bl_array_insert(BlArray* array, long long index, const void* element, long long elementSize);
	void bl_array_remove(BlArray* array, long long index, long long elementSize);
	void bl_array_resize(BlArray* array, long long newLength, long long elementSize);
	BlArray* bl_array_concat(const BlArray* a, const BlArray* b, long long elementSize);
}

BlString* MakeString(const std::string& text);

inline std::string ToStd(const BlString* text)
{
	return std::string(text->data, static_cast<std::size_t>(text->length));
}

#endif // !BL_RUNTIME_H

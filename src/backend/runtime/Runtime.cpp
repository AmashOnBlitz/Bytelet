#include "Runtime.h"
#include <cstdlib>
#include <cstring>
#include <iostream>

extern "C" {

	int bl_line = 0;

	[[noreturn]] void bl_panic(const char* message, int line)
	{
		std::cout.flush();
		std::cerr << "runtime error: " << message << " (line " << line << ")\n";
		std::exit(70);
	}

	[[noreturn]] void bl_native_panic(const char* message)
	{
		bl_panic(message, bl_line);
	}

	void* bl_alloc(long long bytes)
	{
		void* memory = std::calloc(1, static_cast<std::size_t>(bytes));
		if (!memory)
			bl_panic("out of memory", bl_line);
		return memory;
	}

	BlString* bl_str_concat(const BlString* a, const BlString* b)
	{
		const long long length = a->length + b->length;
		auto* result = static_cast<BlString*>(bl_alloc(static_cast<long long>(sizeof(long long)) + length + 1));
		result->length = length;
		std::memcpy(result->data, a->data, static_cast<std::size_t>(a->length));
		std::memcpy(result->data + a->length, b->data, static_cast<std::size_t>(b->length));
		return result;
	}

	BlArray* bl_array_new(long long length, long long elementSize)
	{
		auto* array = static_cast<BlArray*>(bl_alloc(static_cast<long long>(sizeof(BlArray))));
		array->length = length;
		if (length > 0)
			array->data = bl_alloc(length * elementSize);
		return array;
	}

	bool bl_str_eq(const BlString* a, const BlString* b)
	{
		return a->length == b->length
			&& std::memcmp(a->data, b->data, static_cast<std::size_t>(a->length)) == 0;
	}

}

BlString* MakeString(const std::string& text)
{
	const long long length = static_cast<long long>(text.size());
	auto* result = static_cast<BlString*>(bl_alloc(static_cast<long long>(sizeof(long long)) + length + 1));
	result->length = length;
	std::memcpy(result->data, text.data(), text.size());
	return result;
}

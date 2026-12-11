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
		array->capacity = length;
		if (length > 0)
			array->data = bl_alloc(length * elementSize);
		return array;
	}

	void bl_array_reserve(BlArray* array, long long capacity, long long elementSize)
	{
		if (capacity <= array->capacity)
			return;
		long long grow = array->capacity * 2;
		if (grow < capacity) grow = capacity;
		if (grow < 8) grow = 8;
		void* fresh = bl_alloc(grow * elementSize);
		if (array->length > 0)
			std::memcpy(fresh, array->data, static_cast<std::size_t>(array->length * elementSize));
		array->data = fresh;
		array->capacity = grow;
	}

	void bl_array_push(BlArray* array, const void* element, long long elementSize)
	{
		bl_array_reserve(array, array->length + 1, elementSize);
		std::memcpy(static_cast<char*>(array->data) + static_cast<std::size_t>(array->length * elementSize),
				element, static_cast<std::size_t>(elementSize));
		array->length++;
	}

	void bl_array_pop(BlArray* array, void* out, long long elementSize)
	{
		if (array->length <= 0)
			bl_panic("pop on an empty array", bl_line);
		array->length--;
		std::memcpy(out,
			static_cast<char*>(array->data) + static_cast<std::size_t>(array->length * elementSize),
			static_cast<std::size_t>(elementSize));
	}

	void bl_array_insert(BlArray* array, long long index, const void* element, long long elementSize)
	{
		if (index < 0 || index > array->length)
			bl_panic("insert index out of range", bl_line);
		bl_array_reserve(array, array->length + 1, elementSize);
		char* base = static_cast<char*>(array->data);
		std::memmove(base + static_cast<std::size_t>((index + 1) * elementSize),
				base + static_cast<std::size_t>(index * elementSize),
				static_cast<std::size_t>((array->length - index) * elementSize));
		std::memcpy(base + static_cast<std::size_t>(index * elementSize),
				element, static_cast<std::size_t>(elementSize));
		array->length++;
	}

	void bl_array_remove(BlArray* array, long long index, long long elementSize)
	{
		if (index < 0 || index >= array->length)
			bl_panic("remove index out of range", bl_line);
		char* base = static_cast<char*>(array->data);
		std::memmove(base + static_cast<std::size_t>(index * elementSize),
				base + static_cast<std::size_t>((index + 1) * elementSize),
				static_cast<std::size_t>((array->length - index - 1) * elementSize));
		array->length--;
	}

	void bl_array_resize(BlArray* array, long long newLength, long long elementSize)
	{
		if (newLength < 0)
			bl_panic("negative array size", bl_line);
		if (newLength > array->capacity) {
			bl_array_reserve(array, newLength, elementSize);
			char* base = static_cast<char*>(array->data);
			std::memset(base + static_cast<std::size_t>(array->length * elementSize),
					0, static_cast<std::size_t>((newLength - array->length) * elementSize));
		}
		else if (newLength > array->length) {
			char* base = static_cast<char*>(array->data);
			std::memset(base + static_cast<std::size_t>(array->length * elementSize),
					0, static_cast<std::size_t>((newLength - array->length) * elementSize));
		}
		array->length = newLength;
	}

	BlArray* bl_array_concat(const BlArray* a, const BlArray* b, long long elementSize)
	{
		BlArray* result = bl_array_new(a->length + b->length, elementSize);
		if (a->length > 0)
			std::memcpy(result->data, a->data, static_cast<std::size_t>(a->length * elementSize));
		if (b->length > 0)
			std::memcpy(static_cast<char*>(result->data) + static_cast<std::size_t>(a->length * elementSize),
					b->data, static_cast<std::size_t>(b->length * elementSize));
		return result;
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

#ifndef NATIVELIBRARY_H
#define NATIVELIBRARY_H
#include <string>
#include <vector>
#include <type_traits>
#include <utility>
#include "NativeRegistry.h"
#include "../semantic/TypeTable.h"
#include "../semantic/Type.h"

// Notice to my future self:
// Dont change the hell in this file unless
// you are on the verge of extinction
// only your prev self, some google searches,
// stack overflow and god knows whats done here
// it worked and it works

template <class T>
const Type* NativeTypeOf(TypeTable& types);

template <>
inline const Type* NativeTypeOf<void>(TypeTable& t)
{
	return t.Void();
}

template <>
inline const Type* NativeTypeOf<long long>(TypeTable& t)
{
	return t.Int();
}

template <>
inline const Type* NativeTypeOf<int>(TypeTable& t)
{
	return t.Int();
}

template <>
inline const Type* NativeTypeOf<double>(TypeTable& t)
{
	return t.Float();
}

template <>
inline const Type* NativeTypeOf<bool>(TypeTable& t)
{
	return t.Bool();
}

template <>
inline const Type* NativeTypeOf<std::string>(TypeTable& t)
{
	return t.String();
}


template <class Ty>
Ty NativeFromValue(const Value& value);

template <>
inline long long NativeFromValue<long long>(const Value& value)
{
	return value.AsInt();
}

template <>
inline int NativeFromValue<int>(const Value& value)
{
	return static_cast<int>(value.AsInt());
}

template <>
inline double NativeFromValue<double>(const Value& value)
{
	return value.AsFloat();
}

template <>
inline bool NativeFromValue<bool>(const Value& value)
{
	return value.AsBool();
}

template <>
inline std::string NativeFromValue<std::string>(const Value& value)
{
	return value.AsString();
}

inline Value NativeToValue(long long value)
{
    return Value::Int(value);
}

inline Value NativeToValue(int value)
{
    return Value::Int(value);
}

inline Value NativeToValue(double value)
{
    return Value::Float(value);
}

inline Value NativeToValue(bool value)
{
    return Value::Bool(value);
}

inline Value NativeToValue(std::string value)
{
    return Value::String(std::move(value));
}

template <class ReturnType, class... Args, std::size_t... I>
Value CallNative(
	ReturnType(*function)(Args...),
	const std::vector<Value>& values,
	std::index_sequence<I...>)
{
	if constexpr (std::is_void_v<ReturnType>)
	{
		function(
			// decay_t -> conv func types to pointer types
			NativeFromValue<std::decay_t<Args>>(
				values[I]
			)...);
		return Value::Void();
	}
	else
	{
		ReturnType result = function(
			NativeFromValue<std::decay_t<Args>>(
				values[I]
			)...);
		return NativeToValue(std::move(result));
	}
}

class NativeLibrary {
public:
	NativeLibrary(
		NativeRegistry& registry,
		TypeTable& types,
		std::string library,
		std::string cppHeader,
		std::string cppPrefix
	);

	template <class Sig>
	void Function(const std::string& name, Sig* function)
	{
		AddTyped(name, function);
	}
	
	void Custom(
		const std::string& name,
		const std::vector<const Type*>& params,
		const Type* returnType,
		NativeImpl impl,
		const std::string& cppCall
	);

	void Constant(
		const std::string& name,
		const Type* type,
		const Value& value,
		const std::string& cppExpr
	);

private:
	template <class R, class... Args>
	void AddTyped(const std::string& name, R(*function)(Args...))
	{
		NativeFunction fn;
		fn.name = name;
		fn.library = mLibrary;
		fn.params = {
			NativeTypeOf<std::decay_t<Args>>(mTypes)...
		};
		fn.returnType = NativeTypeOf<std::decay_t<R>>(
			mTypes
		);
		fn.impl = [function](const std::vector<Value>& args) {
			return CallNative(
				function,
				args,
				std::index_sequence_for<Args...>{}
			);
		};
		fn.cppCall = mPrefix + name;
		fn.cppHeader = mHeader;
		mRegistry.Add(fn);
	}

private:
	NativeRegistry& mRegistry;
	TypeTable& mTypes;
	std::string mLibrary;
	std::string mHeader;
	std::string mPrefix;
};

#endif // !NATIVELIBRARY_H
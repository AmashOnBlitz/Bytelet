#ifndef NATIVELIBRARY_H
#define NATIVELIBRARY_H
#include <string>
#include <vector>
#include <type_traits>
#include <utility>
#include <memory>
#include <functional>
#include <stdexcept>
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

template <class T> class NativeStruct;
template <class T> class NativeClass;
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
		AddTyped(name, name, function);
	}

	// Script name differs from the Cpp name
	template <class Sig>
	void FunctionAs(const std::string& name, const std::string& cppName, Sig* function)
	{
		AddTyped(name, cppName, function);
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

	template <class T>
	NativeStruct<T> Struct(const std::string& name);

	template <class T>
	NativeClass<T> Class(const std::string& name);

	NativeRegistry& Registry() { 
		return mRegistry;
	}
	TypeTable& Types() {
		return mTypes; 
	}
	const std::string& Name() const {
		return mLibrary; 
	}
	const std::string& Header() const {
		return mHeader;
	}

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
		fn.cppCall = mPrefix + cppName;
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

template <class T, class... Args, std::size_t... I>
Value ConstructNative(
	const Type* type,
	const std::vector<Value>& args,
	std::index_sequence<I...>
)
{
	auto object = std::make_shared<Object>();
	object->type = type;
	object->native = std::make_shared<T>(
		NativeFromValue<std::decay_t<Args>>(args[I])...
	);
	return Value::FromObject(object);
}

template <class T, class R, class... A, class F, std::size_t... I>
Value CallMethod(
	F method,
	const std::vector<Value>& args,
	std::index_sequence<I...>
)
{
	T& self = *std::static_pointer_cast<T>(
		args[0].AsObject()->native
	);

	if constexpr (std::is_void_v<R>) {
		std::invoke(
			method,
			self,
			NativeFromValue<std::decay_t<A>>(args[I + 1])...
		);
		return Value::Void();
	}
	else {
		R result = std::invoke(
			method,
			self,
			NativeFromValue<std::decay_t<A>>(args[I + 1])...
		);
		return NativeToValue(std::move(result));
	}
}

template <class T>
class NativeClass {
public:
	NativeClass(NativeLibrary& library, const std::string& name)
		: mLibrary(&library), mName(name)
	{
		mType = library.Types().DeclareNative(name, true);
		if (!mType) throw std::logic_error("native type name already in use: " + name);
	}

	template <class... Args>
	void Constructor()
	{
		NativeFunction fn;
		fn.name = mName;
		fn.library = mLibrary->Name();
		fn.params = { NativeTypeOf<std::decay_t<Args>>(mLibrary->Types())... };
		fn.returnType = mType;
		const Type* type = mType;
		fn.impl = [type](const std::vector<Value>& args) {
			return ConstructNative<T, Args...>(type, args, std::index_sequence_for<Args...>{});
		};
		fn.cppCall = mName;
		fn.cppHeader = mLibrary->Header();
		mLibrary->Registry().Add(fn);
	}

	template <class R, class... A>
	void Method(const std::string& name, R(T::* method)(A...)) { AddMethod<R, A...>(name, method); }

	template <class R, class... A>
	void Method(const std::string& name, R(T::* method)(A...) const) { AddMethod<R, A...>(name, method); }

	const Type* TypePtr() const { return mType; }

private:
	template <class R, class... A, class F>
	void AddMethod(const std::string& name, F method)
	{
		NativeFunction fn;
		fn.name = name;
		fn.library = mLibrary->Name();
		fn.isMethod = true;
		fn.params = { mType, NativeTypeOf<std::decay_t<A>>(mLibrary->Types())... };
		fn.returnType = NativeTypeOf<std::decay_t<R>>(mLibrary->Types());
		fn.impl = [method](const std::vector<Value>& args) {
			return CallMethod<T, R, A...>(method, args, std::index_sequence_for<A...>{});
		};
		fn.cppCall = name;
		fn.cppHeader = mLibrary->Header();
		mLibrary->Registry().Add(fn);
	}

	NativeLibrary* mLibrary;
	std::string mName;
	const Type* mType;
};

template <class T>
NativeStruct<T> NativeLibrary::Struct(const std::string& name)
{
	return NativeStruct<T>(*this, name);
}

template <class T>
NativeClass<T> NativeLibrary::Class(const std::string& name)
{
	return NativeClass<T>(*this, name);
}

#endif // !NATIVELIBRARY_H
#include "NativeLibrary.h"

NativeLibrary::NativeLibrary(
    NativeRegistry& registry,
    TypeTable& types,
    std::string library,
    std::string cppHeader,
    std::string cppPrefix
)
    : mRegistry(registry),
    mTypes(types),
    mLibrary(std::move(library)),
    mHeader(std::move(cppHeader)),
    mPrefix(std::move(cppPrefix))
{
}

void NativeLibrary::Custom(
    const std::string& name,
    const std::vector<const Type*>& params,
    const Type* returnType,
    NativeImpl impl,
    const std::string& cppCall
)
{
    NativeFunction fn;
    fn.name = name;
    fn.library = mLibrary;
    fn.params = params;
    fn.returnType = returnType;
    fn.impl = std::move(impl);
    fn.cppCall = cppCall;
    fn.cppHeader = mHeader;
    mRegistry.Add(fn);
}

void NativeLibrary::Constant(
    const std::string& name,
    const Type* type,
    const Value& value,
    const std::string& cppExpr
)
{
    NativeConstant constant;
    constant.name = name;
    constant.library = mLibrary;
    constant.type = type;
    constant.value = value;
    constant.cppExpr = cppExpr;
    constant.cppHeader = mHeader;
    mRegistry.AddConstant(constant);
}

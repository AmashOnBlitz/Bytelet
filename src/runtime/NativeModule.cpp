#include "NativeModule.h"

NativeModule::NativeModule(
    NativeRegistry& registry,
    TypeTable& types,
    std::string module,
    std::string cppHeader,
    std::string cppPrefix
)
    : mRegistry(registry),
    mTypes(types),
    mModule(std::move(module)),
    mHeader(std::move(cppHeader)),
    mPrefix(std::move(cppPrefix))
{
}

void NativeModule::Custom(
    const std::string& name,
    const std::vector<const Type*>& params,
    const Type* returnType,
    NativeImpl impl,
    const std::string& cppCall
)
{
    NativeFunction fn;
    fn.name = name;
    fn.module = mModule;
    fn.params = params;
    fn.returnType = returnType;
    fn.impl = std::move(impl);
    fn.cppCall = cppCall;
    fn.cppHeader = mHeader;
    mRegistry.Add(fn);
}

void NativeModule::Constant(
    const std::string& name,
    const Type* type,
    const Value& value,
    const std::string& cppExpr
)
{
    NativeConstant constant;
    constant.name = name;
    constant.module = mModule;
    constant.type = type;
    constant.value = value;
    constant.cppExpr = cppExpr;
    constant.cppHeader = mHeader;
    mRegistry.AddConstant(constant);
}

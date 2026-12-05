
#include "NativeRegistry.h"

bool NativeRegistry::Add(const NativeFunction& function)
{
    if (FindExact(
        function.library,
        function.name,
        function.params
    ) == nullptr) {
        mFunctions.push_back(function);
        return true;
    }

    return false;
}

bool NativeRegistry::AddConstant(const NativeConstant& constant)
{
    if (FindConstant(
        constant.library,
        constant.name
    ) == nullptr) {
        mConstants.push_back(constant);
        return true;
    }

    return false;
}

std::vector<const NativeFunction*> NativeRegistry::FindByName(
    const std::string& name
) const {
    std::vector<const NativeFunction*> matches;

    for (const auto& function : mFunctions) {
        if (function.name == name)
            matches.push_back(&function);
    }

    return matches;
}

const NativeFunction* NativeRegistry::FindExact(
    const std::string& name,
    const std::vector<const Type*>& params
) const {
    for (const auto& function : mFunctions) {
        if (function.name == name && function.params == params)
            return &function;
    }

    return nullptr;
}

const NativeConstant* NativeRegistry::FindConstant(
    const std::string& name
) const {
    for (const auto& constant : mConstants) {
        if (constant.name == name)
            return &constant;
    }

    return nullptr;
}

std::vector<const NativeFunction*> NativeRegistry::FindByLibrary(
    const std::string& library,
    const std::string& name
) const {
    std::vector<const NativeFunction*> matches;

    for (const auto& function : mFunctions) {
        if (function.library == library && function.name == name)
            matches.push_back(&function);
    }

    return matches;
}

const NativeFunction* NativeRegistry::FindExact(
    const std::string& library,
    const std::string& name,
    const std::vector<const Type*>& params
) const {
    for (const auto& function : mFunctions) {
        if (
            function.library == library &&
            function.name == name &&
            function.params == params
            ) {
            return &function;
        }
    }

    return nullptr;
}

const NativeConstant* NativeRegistry::FindConstant(
    const std::string& library,
    const std::string& name
) const {
    for (const auto& constant : mConstants) {
        if (constant.library == library && constant.name == name)
            return &constant;
    }

    return nullptr;
}

std::string MangleName(
    const std::string& name,
    const std::vector<const Type*>& params
) {
    std::string processedName = name + "__";

    bool firstIt = true;

    for (const auto type : params) {
        if (!firstIt)
            processedName += "_";
        else
            firstIt = false;

        processedName += type->name;
    }

    return processedName;
}

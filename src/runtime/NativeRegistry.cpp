#include "NativeRegistry.h"

bool NativeRegistry::Add(const NativeFunction& function)
{
	if (FindExact(function.name, function.params) == nullptr) {
		mFunctions.push_back(function);
		return true;
	}
	return false;
}

bool NativeRegistry::AddConstant(const NativeConstant& constant)
{
	if (FindConstant(constant.name) == nullptr) {
		mConstants.push_back(constant);
		return true;
	}
	return false;
}

std::vector<const NativeFunction*> NativeRegistry::FindByName(
	const std::string& name
) 
const {
	std::vector<const NativeFunction*> matches;

	for (const auto &it : mFunctions) {
		if (it.name == name)
			matches.push_back(&it);
	}

	return matches;
}

const NativeFunction* NativeRegistry::FindExact(
	const std::string& name,
	const std::vector<const Type*>& params
) 
const {
	const NativeFunction* match = nullptr;

	for (const auto& it : mFunctions) {
		if (it.name == name && it.params == params) {
			match = &it;
			break;
		}
	}
	return match;
}

const NativeConstant* NativeRegistry::FindConstant(const std::string& name) const
{
	const NativeConstant* constFound = nullptr;

	for (const auto& it : mConstants) {
		if (it.name == name) {
			constFound = &it;
			break;
		}
	}

	return constFound;
}

std::string MangleName(const std::string& name, const std::vector<const Type*>& params)
{
	std::string processedName = name + "__";
	bool firstIt = true;
	for (const auto it : params) {
		if (!firstIt)
			processedName += "_";
		else
			firstIt = !firstIt;
		processedName += it->name;
	}
	return processedName;
}

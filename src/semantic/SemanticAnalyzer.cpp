#include "SemanticAnalyzer.h"
#include <algorithm>
#include <cctype>

namespace {

	int EditDistance(const std::string& a, const std::string& b)
	{
		std::vector<int> prev(b.size() + 1);
		std::vector<int> cur(b.size() + 1);

		for (std::size_t j = 0; j <= b.size(); j++) prev[j] = static_cast<int>(j);

		for (std::size_t i = 1; i <= a.size(); i++) {
			cur[0] = static_cast<int>(i);
			for (std::size_t j = 1; j <= b.size(); j++) {
				int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
				cur[j] = std::min({ prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + cost });
			}
			prev = cur;
		}
		return prev[b.size()];
	}

	std::string ClosestName(const std::string& word, const std::vector<std::string>& options)
	{
		std::string best;
		int bestDistance = 3;
		for (const std::string& option : options) {
			int d = EditDistance(word, option);
			if (d < bestDistance) {
				bestDistance = d;
				best = option;
			}
		}
		return best;
	}

	std::string DidYouMean(const std::string& word, const std::vector<std::string>& options)
	{
		std::string best = ClosestName(word, options);
		if (best.empty()) return "";
		return "; did you mean '" + best + "'?";
	}
}

SemanticAnalyzer::SemanticAnalyzer(
	TypeTable& types,
	NativeRegistry& natives,
	FunctionTable& functions,
	DiagnosticList& diags,
	const std::string& file)
	: mTypes(types), mNatives(natives), mFunctions(functions), mDiags(diags), mFile(file)
{
	for (const NativeFunction& native : mNatives.Functions()) {
		FunctionSymbol symbol;
		symbol.name = native.name;
		symbol.library = native.library;
		symbol.params = native.params;
		symbol.returnType = native.returnType;
		symbol.native = &native;
		symbol.isMethod = native.isMethod;
		mFunctions.Add(symbol);
	}

	mImported.insert("prelude");
}

void SemanticAnalyzer::Error(int line, int column, const std::string& message)
{
	mDiags.Add(Stage::Semantic, mFile, line, column, message);
}

std::string SemanticAnalyzer::TypeList(const std::vector<const Type*>& types) const
{
	std::string text;
	for (std::size_t i = 0; i < types.size(); i++) {
		if (i > 0) text += ", ";
		text += types[i]->name;
	}
	return text;
}

std::string SemanticAnalyzer::ConversionHint(const Type* from, const Type* to) const
{
	if (from == mTypes.Float() && to == mTypes.Int())
		return "; use 'as Int' to cut off the decimals";
	if (from == mTypes.String() && to->IsNumeric())
		return "; use parseInt(...) or parseFloat(...) to read a number from text";
	if (to == mTypes.String() && (from->IsNumeric() || from == mTypes.Bool()))
		return "; use \"${x}\" or toString(x) to turn it into text";
	return "";
}

void SemanticAnalyzer::PushScope()
{
	Scope* parent = mScopes.empty() ? nullptr : mScopes.back().get();
	mScopes.push_back(std::make_unique<Scope>(parent));
}

void SemanticAnalyzer::PopScope()
{
	mScopes.pop_back();
}

Scope& SemanticAnalyzer::Current()
{
	return *mScopes.back();
}

bool SemanticAnalyzer::KnownLibrary(const std::string& name) const
{
	for (const NativeFunction& f : mNatives.Functions())
		if (f.library == name) return true;
	for (const NativeConstant& c : mNatives.Constants())
		if (c.library == name) return true;
	return false;
}

std::vector<std::string> SemanticAnalyzer::LibraryNames() const
{
	std::set<std::string> names;
	for (const NativeFunction& f : mNatives.Functions()) names.insert(f.library);
	for (const NativeConstant& c : mNatives.Constants()) names.insert(c.library);
	return std::vector<std::string>(names.begin(), names.end());
}

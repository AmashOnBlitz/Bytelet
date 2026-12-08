#ifndef SEMANTICANALYZER_H
#define SEMANTICANALYZER_H
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "../diagnostics/Diagnostic.h"
#include "../frontend/Ast.h"
#include "../runtime/NativeRegistry.h"
#include "FunctionTable.h"
#include "Scope.h"
#include "TypeTable.h"

class SemanticAnalyzer {
public:
	SemanticAnalyzer(
		TypeTable& types,
		NativeRegistry& natives,
		FunctionTable& functions,
		DiagnosticList& diags,
		const std::string& file
	);

private:
	void Error(int line, int column, const std::string& message);
	bool IsError(const Type* type) const { return type == mTypes.Error(); }
	std::string TypeList(const std::vector<const Type*>& types) const;
	std::string ConversionHint(const Type* from, const Type* to) const;
	void PushScope();
	void PopScope();
	Scope& Current();

	bool KnownLibrary(const std::string& name) const;
	std::vector<std::string> LibraryNames() const;

private:
	TypeTable& mTypes;
	NativeRegistry& mNatives;
	FunctionTable& mFunctions;
	DiagnosticList& mDiags;
	std::string mFile;
	std::set<std::string> mImported;
	std::vector<std::unique_ptr<Scope>> mScopes;
	std::vector<std::pair<TypeDeclStatement*, const Type*>> mDeclaredTypes;
	int mNextSymbolId = 1;
	const Type* mCurrentType = nullptr;
	bool mAllowNative = false;
};

#endif

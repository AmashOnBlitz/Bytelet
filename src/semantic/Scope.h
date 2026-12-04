#pragma once

#include <map>
#include <string>
#include "Type.h"

enum class SymbolKind {
	Variable,
	Parameter
};

struct Symbol {
	SymbolKind kind;
	std::string name;
	const Type* type;
	bool isMutable;
	int line;
	int column;
};

class Scope {
public:
	explicit Scope(Scope* parent = nullptr) : mParent(parent) {}

	bool Declare(const Symbol& symbol);

	const Symbol* Lookup(const std::string& name) const;
	const Symbol* LookupLocal(const std::string& name) const;
	Scope* Parent() const { return mParent; }

private:
	Scope* mParent;
	std::map<std::string, Symbol> mSymbols;
};
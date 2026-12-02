#pragma once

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
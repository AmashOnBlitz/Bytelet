#ifndef SHIM_H
#define SHIM_H
#include <string>
#include <llvm/IR/Module.h>
#include "../runtime/NativeRegistry.h"
#include "../semantic/TypeTable.h"

bool GenerateShim(
	const llvm::Module& module,
	const NativeRegistry& natives,
	TypeTable& types,
	std::string& source,
	std::string& error
);

#endif // !SHIM_H

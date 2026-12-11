#ifndef CODEGEN_H
#define CODEGEN_H
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Intrinsics.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include "../diagnostics/Diagnostic.h"
#include "../frontend/Ast.h"
#include "../semantic/FunctionTable.h"
#include "../semantic/TypeTable.h"

class CodeGen {
public:
	CodeGen(TypeTable& types, DiagnosticList& diags, const std::string& file);

	bool Generate(std::vector<StatementPointer>& program);
	std::unique_ptr<llvm::Module> TakeModule();

private:
	struct CodegenError {};
	struct LoopTargets {
		llvm::BasicBlock* continueTo;
		llvm::BasicBlock* breakTo;
	};

	[[noreturn]] void Unsupported(int line, int column, const std::string& what);
	llvm::Type* LowerType(const Type* type, int line, int column);

	llvm::Function* FunctionFor(const FunctionSymbol& symbol, int line, int column);
	llvm::FunctionCallee RuntimeFunction(
		const std::string& name,
		llvm::Type* result,
		const std::vector<llvm::Type*>& params
	);
	llvm::Constant* StringConstant(const std::string& text);
	llvm::Value* ZeroValue(const Type* type, int line, int column);
	void StoreLine(int line);
	llvm::FunctionCallee PanicFunction();
	llvm::BasicBlock* Block(const std::string& name);
	llvm::AllocaInst* EntryAlloca(llvm::Type* type, const std::string& name);
	bool Terminated() const;

	void DeclareProgram(std::vector<StatementPointer>& program);
	void EmitGlobals(std::vector<StatementPointer>& program);
	void EmitFunction(FunctionStatement& function);
	void EmitEntry(std::vector<StatementPointer>& program);

	void EmitStatement(const Statement& stmt);
	void EmitBlock(const BlockStatement& block);
	void EmitVarDecl(const VarDeclStatement& decl);
	void EmitAssign(const AssignStatement& assign);
	void EmitIf(const IfStatement& stmt);
	void EmitWhile(const WhileStatement& stmt);
	void EmitFor(const ForStatement& stmt);
	void EmitForRange(const ForRange& stmt);
	void EmitReturn(const ReturnStatement& stmt);

	llvm::Value* Expr(const Expression& expr);
	llvm::Value* EmitConstant(const NativeConstant& constant, int line, int column);
	llvm::Value* EmitUnary(const UnaryExpr& unary);
	llvm::Value* EmitBinary(const BinaryExpr& binary);
	llvm::Value* EmitLogic(const BinaryExpr& binary);
	llvm::Value* EmitCall(const CallExpr& call);
	llvm::Value* EmitCast(const CastExpr& cast);
	llvm::Value* EmitInterpolated(const InterpolatedExpr& interp);
	llvm::Value* EmitText(const Expression& expr, const FunctionSymbol* converter);
	llvm::Value* EmitStringOp(const std::string& op, llvm::Value* left, llvm::Value* right);
	llvm::Value* Place(const Expression& target);

	llvm::Value* Arith(
		const std::string& op,
		const Type* type,
		llvm::Value* left,
		llvm::Value* right,
		int line
	);
	llvm::Value* Compare(
		const std::string& op,
		const Type* type,
		llvm::Value* left,
		llvm::Value* right
	);
	llvm::Value* Checked(
		llvm::Intrinsic::ID id,
		llvm::Value* left,
		llvm::Value* right,
		int line
	);
	llvm::Value* DivMod(
		bool isDivide,
		llvm::Value* left,
		llvm::Value* right,
		int line
	);
	void GuardPanic(llvm::Value* condition, const std::string& message, int line);

private:
	TypeTable& mTypes;
	DiagnosticList& mDiags;
	std::string mFile;
	llvm::LLVMContext mContext;
	std::unique_ptr<llvm::Module> mModule;
	llvm::IRBuilder<> mBuilder;
	llvm::Function* mCurrent = nullptr;
	llvm::Function* mGlobalInit = nullptr;
	std::map<int, llvm::Value*> mLocals;
	std::map<int, llvm::GlobalVariable*> mGlobals;
	std::map<std::string, llvm::Constant*> mStrings;
	std::vector<LoopTargets> mLoops;
};

#endif // !CODEGEN_H

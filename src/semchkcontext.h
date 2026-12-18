#pragma once

#include <stack>
#include "statement.h"
#include "expr.h"



class SymbolTable;

enum class BlockOwner
{
	None       = 0,

	Atomic     = 1 << 0,
	Catch      = 1 << 1,
	Class      = 1 << 2,
	Ctor       = 1 << 3,
	Dtor       = 1 << 17,
	Else       = 1 << 4,
	For        = 1 << 5,
	If         = 1 << 6,
	Interface  = 1 << 7,
	Operator   = 1 << 9,
	Routine    = 1 << 10,
	Switch     = 1 << 11,
	Try        = 1 << 12,
	Union      = 1 << 13,
	Until      = 1 << 14,
	While      = 1 << 15,
};

class SemCheckContext
{
public:

	void pushBlockOwner(BlockOwner ob );
	void popBlockOwner();

	bool canBreak() const;
	bool canCase() const;
	bool canContinue() const;
	bool canDefault() const;
	bool canReturn() const;

	bool validBlockNesting() const;

	bool inTypeDef() const;

	SymbolTable * topSymTbl() { return symtbl_; }

	void pushSwitchCondType( const Type * ct ){ switchCondType_.push(ct); }
	void popSwitchCondType()			  		{ switchCondType_.pop(); }
	const Type * switchCondType() const { return switchCondType_.top(); }

	const Type	* returnType() const		{ return returnType_; }
	void returnType( const Type * rt ) 	{ returnType_ = rt; }

private:

	std::vector<BlockOwner> blockOwners_;

	SymbolTable * symtbl_;
	std::stack<const Type * > switchCondType_;

	const Type * returnType_;
};

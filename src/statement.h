#pragma once

#include <vector>
#include <memory>
#include <string>
#include "opus.h"
#include "symtbl.h"
#include "type.h"
#include "expr.h"
#include "token.h"


class GenCodeContext;
class SemCheckContext;


class Statement
{
public:
	Statement( int s, int e ):startLine_(s), endLine_(e) 
	{
	}
	virtual ~Statement() {}

	virtual bool genCode( GenCodeContext & ) const = 0;
	virtual const Type * semCheck( SemCheckContext & )  const= 0;
	
protected:
	int	startLine_;
	int endLine_;
};

///////////////////////////////////////////////////////////////////////////

class Empty: public Statement
{
public:
	Empty( int s):Statement(s,s) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class Block: public Statement
{
public:
	Block( 
		int start, int e, 
		SymbolTable * st,
		std::vector<Statement *> * sts = nullptr ):
		Statement(start,e), statements_(sts), symtbl_(st) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	std::vector<Statement *>::iterator begin() { return statements_->begin();}
	std::vector<Statement *>::iterator end()   { return statements_->end(); }

private:
	std::vector<Statement *> * statements_;
	SymbolTable	* symtbl_;
};

class AtomicBlock: public Statement
{
public:
	AtomicBlock( 
		int start, int e, 
		SymbolTable * st,
		Statement 	* s = nullptr ):
		Statement(start,e), block_(s), symtbl_(st) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Statement 	* block_;
	SymbolTable	* symtbl_;
};

class ExprStatement : public Statement
{
public:
	ExprStatement( int s, int e, Expr * ex ):Statement(s,e), expr_(ex) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Expr * expr_;
};

class Definition: public Statement
{
public:
	Definition( int s, int e ):Statement(s,e), isPrivate_(false) {}
	void isPrivate() { isPrivate_ = true; }

private:
	bool isPrivate_;
};

class Private: public Definition
{
public:
	Private( int start, int e, SymbolTable * st):Definition(start,e), symtbl_(st) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
	SymbolTable	* symtbl_;
};

class TemplateParam;

class TypeDef: public Definition, public Type
{
public:
	TypeDef(int start, int e, 
			const char 									* name,
			std::vector<TemplateParam *>* params, 
			std::vector<Type *>   			* bases,
			SymbolTable 								* st,
			Block 											* s = nullptr ): 
		Definition(start,e), 
		Type(name),
		params_(params),
		bases_(bases),
		body_(s),
		symtbl_(st)
	{}

	TypeDef(int start, int e, 
			const std::string 					& name,
			std::vector<TemplateParam *>* params, 
			std::vector<Type *>   			* bases,
			SymbolTable 								* st,
			Block 											* s = nullptr ): 
		Definition(start,e), 
		Type(name),
		params_(params),
		bases_(bases),
		body_(s),
		symtbl_(st)
	{}

private:
	std::vector<TemplateParam *>* params_;
	std::vector<Type *>	* bases_;
	Block       *	body_;
	SymbolTable	* symtbl_;
};

enum class Pointer
{
	NONE				= 0,
	OPTIONAL    = '?',
	UNIQUE_PTR	= '*',
	SHARED_PTR	= '^',
	WEAK_PTR		= '+'
};

class TypeArg
{
public:
	TypeArg( Type * type ):type_(type) {}
	TypeArg( Expr * expr ):expr_(expr) {}

private:
	Type * type_;
	Expr *	expr_;
};

class TypeInstance : public Definition, public Type
{
public:
	TypeInstance( int start, int e, Type * base, unsigned declarators, 
		std::vector<TypeArg *> & typeArgs, 
		std::vector<Expr *> & dims,
		Pointer	typePtr,
		Pointer	elePtr );

private:
	Type * baseType_;
	unsigned declarators_;
	std::vector<TypeArg *> typeArgs_;
	std::vector<Expr *> dims_;
	Pointer	typePtr_;
	Pointer	elePtr_;
};

class EnumMember: public Statement, public Symbol
{
public:
    EnumMember( int start, int e, const char * n, Expr * v = nullptr ):
        Statement(start,e),
		Symbol(n),
        value_(v)
    {
    }
    EnumMember( int start, int e, const std::string & n, Expr * v = nullptr ):
        Statement(start,e),
		Symbol(n),
        value_(v)
    {
    }

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
    Expr * value_;
};

class Enum : public Definition, public Type
{
public:
	Enum( 
		int start, int e,
		const char 	* n, 
		Type 				* base,
		SymbolTable * st,
		std::vector<Statement * > * sts = nullptr ): 
		Definition(start,e), 
		Type(n), 
		base_(base), 
		sts_(sts),
		symtbl_(st)
	{}

	Enum( 
		int start, int e,
		const std::string & n, 
		Type * base,
		SymbolTable * st,
		std::vector<Statement * > * sts = nullptr ): 
		Definition(start,e), 
		Type(n), 
		base_(base), 
		sts_(sts),
		symtbl_(st)
	{}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	bool eqCompareTo( const Type * ) const final;
	bool compareTo( const Type * ) const final;
	bool assignableTo( const Type * ) const final;

	TID tid() const { return TID::ENUM; }

private:
	Type	* base_;
	std::vector<Statement * > * sts_;
	SymbolTable	* symtbl_;
};

class Class: public TypeDef
{
public:
	Class( 
		int start, int e, 
		const std::string 					& n, 
		std::vector<TemplateParam *>* params, 
		std::vector<Type *>   			* bases,
		SymbolTable									* st,
		Block 											* mbrs = nullptr ):
			TypeDef(start,e,n,params, bases, st, mbrs),
			ctype_(isClass)
	{}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	bool eqCompareTo( const Type * ) const final;
	bool compareTo( const Type * ) const final;
	bool assignableTo( const Type * ) const final;

	enum CType	{ isClass, isInterface, isUnion };

	CType	ctype() const				{ return ctype_; }
	void 	ctype( CType ct ) 	{ ctype_ = ct; }

	TID tid() const	
	{ 
		return ctype_ == isClass ? 
			TID::CLASS : 
			( ctype_ == isInterface ? 
				TID::INTERFACE : 
				TID::UNION ); 
	}

private:
	
	CType	ctype_;
};

class Relation: public TypeDef
{
public:
	Relation( 
		int start, int e, 
		const std::string 						& n, 
		std::vector<TemplateParam *>  * params, 
		std::vector<Type *>   				* bases,
		SymbolTable										* st,
		Block 												* mbrs = nullptr ):
			TypeDef(start,e,n,params,bases, st, mbrs)
	{}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	bool eqCompareTo( const Type * ) const final;
	bool compareTo( const Type * ) const final;
	bool assignableTo( const Type * ) const final;

private:
	
};

class VarDef: public Definition, public Variable
{
public:
	VarDef( int start, int e, 
		Type       * t, 
		const char * n, 
		Expr       * iv = nullptr ): 
	Definition(start,e), 
	Variable(n),
	type_(t),
	init_(iv)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	Type * type() const { return type_; }

private:
  Type *    type_;
  std::string from_;
  Expr      * init_;
};

class Arg: public Definition, public Variable
{
public:
	Arg( int start, int e, Type * t, const std::string & n, Expr * d = nullptr ): 
		Definition(start,e),
		Variable(n),
		type_(t),
		default_(d)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Type   * type_;
	Expr   * default_;
};

class TemplateParam: public Variable
{
public:
	TemplateParam( int s, const char * n): Variable(n), line_(s) {}
	TemplateParam( int s, const std::string & n): Variable(n), line_(s) {}
	TemplateParam( int s, Type * t, const char * n): 
		Variable(n), line_(s), type_(t) {}
	TemplateParam( int s, Type * t, const std::string & n): 
		Variable(n), line_(s), type_(t) {}

	bool genCode( GenCodeContext & ) const;
	const Type * semCheck( SemCheckContext & ) const;

	Type	* type() { return type_; }

private:
	int	line_;

	Type * type_;
};

class TemplateArg
{
public:
	TemplateArg( int s, const std::string & name, std::vector<TemplateArg *> * args = nullptr );
	TemplateArg( int s, Expr * e );

private:

};

class Executable: public Definition
{
public:
	Executable( 
		int start, int e, 
		SymbolTable * st,
		Statement 	* s ) : Definition(start,e), body_(s), symtbl_(st) {}

protected:
	Statement * body_;
	SymbolTable	* symtbl_;
};

// Definition or declaration
class FunctionDef: public Executable, public FunctionType
{
public:
	FunctionDef( 
		int start, int e, 
		int 								dec,
		Type 							* t, 
		const char 				* n, 
		std::vector<Arg *>* args, 
		SymbolTable 			* st,
		Block 						* bl = nullptr ):
			Executable(start,e,st,bl),
			FunctionType(dec, n, t, args )
	{
	}
	~FunctionDef();

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class PureFuncDef: public Executable, public FunctionType
{
public:
	PureFuncDef( 
		int start, int e, 
		Type 							* t, 
		const char 				* n, 
		std::vector<Arg *>* args, 
		SymbolTable				* st,
		Expr 							* ex = nullptr ):
			Executable(start,e, st, new ExprStatement(start,e, ex)),
			FunctionType(0, n, t, args )
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class OperatorDef: public Executable, public FunctionType
{
public:
	OperatorDef( 
		int start, int e, 
		Type 								* t, 
		ID 										n, 
		std::vector<Arg *> 	* args, 
		SymbolTable					* st,
		Statement 					* bl = nullptr ):
			Executable(start,e, st, bl),
			FunctionType(0, opName(n), t, args )
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	const char * opName( ID );
};

class CtorDef: public Executable, public FunctionType
{
public:
	CtorDef( 
		int start, int e, 
		const char 				* n, 
		std::vector<Arg *>* args, 
		SymbolTable				* st,
		Statement 				* bl = nullptr ):
		Executable(start,e, st, static_cast<Block *>(bl)),
		FunctionType(0, n, nullptr, args )
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class Import: public Statement
{
public:
	// TODO
};

class RelDelete: public Statement
{
public:
	// TODO
};

class RelInsert: public Statement
{
public:
	// TODO
};

class RelUpdate: public Statement
{
public:
	// TODO
};

class If: public Statement
{
public:
	If( 
		int start, int e, 
		Expr				* c, 
		Statement		* ist,
		SymbolTable	* st ):
		Statement(start,e), cond_(c),variable_(nullptr), if_(ist), symtbl_(st)
	{
	}

	If( int start, int e, VarDef * vd, Statement * ist, SymbolTable * st ):
		Statement(start,e), cond_(nullptr),variable_(vd), if_(ist), symtbl_(st)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	void addElse( Statement * s ) { else_ = s; }
private:
   Expr      * cond_;
   VarDef    * variable_;
   Statement * if_;
   Statement * else_;
	SymbolTable	* symtbl_;
};

class For: public Statement
{
public:
	For( 
		int start, int e, 
		Expr 			* in, 
		Expr			* c, 
		Expr			* i, 
		Statement * s,
		SymbolTable * st ):
		Statement(start,e), 
		init_(in), 
		variable_(nullptr), 
		cond_(c), 
		incr_(i), 
		statement_(s), 
		symtbl_(st)
	{
	}

	For( 
		int start, int e, 
		VarDef 			* f, 
		Expr 				* c, 
		Expr 				* i, 
		Statement 	* s,
		SymbolTable * st ):
		Statement(start,e), 	
		init_(nullptr), 
		variable_(f), 
		cond_(c), 
		incr_(i), 
		statement_(s),
		symtbl_(st)
	{
	}

	For( 
		int start, int e, 
		Expr 				* c, 
		Expr 				* i, 
		Statement 	* s,
		SymbolTable * st ):
		Statement(start,e), init_(nullptr), variable_(nullptr), cond_(c), incr_(i),
		statement_(s),symtbl_(st)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:

	Expr			* init_;
	VarDef		* variable_;
	Expr			* cond_;
	Expr			* incr_;
	Statement	* statement_;
	SymbolTable	* symtbl_;
};

class Default: public Statement
{
public:
	Default( int start, int e ):Statement(start,e) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class Continue: public Statement
{
public:
	Continue( int s ):Statement(s,s) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class Break: public Statement
{
public:
	Break( int s ):Statement(s,s) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;
};

class Return: public Statement
{
public:
	Return( int start, int e, Expr * v ):Statement(start,e), value_(v) {}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Expr * value_;
};

class Assert: public Statement
{
public:
	Assert( int start, int e, Expr * ex ): Statement(start,e), expr_(ex)
	{
	}
	
	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Expr * expr_;
};


class Case: public Statement
{
public:
	Case( int start, int e, Expr * ex ): Statement(start,e), expr_(ex)
	{
	}
	
	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Expr * expr_;
};

class Switch: public Statement
{
public:
	Switch( 
		int start, int e, 
		Expr 				* con, 
		Statement 	* s,
		SymbolTable * st ):
		Statement(start,e), cond_(con), varDef_(nullptr), statement_(s), symtbl_(st)
	{
	}
	Switch( 
		int start, int e, 
		VarDef 			* var, 
		Statement 	* s,
		SymbolTable * st ):
		Statement(start,e), cond_(nullptr), varDef_(var), statement_(s), symtbl_(st)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Expr 			* cond_;
	VarDef		* varDef_;
	Statement	* statement_;
	SymbolTable	* symtbl_;
};

class CatchBlock: public Statement
{
public:
	CatchBlock( 
		int start, int e, 
		Statement 	* d, 
		Statement 	* s,
		SymbolTable	* st ):
		Statement(start,e), var_(d), block_(s),symtbl_(st)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:
	Statement	* var_;
	Statement	* block_;
	SymbolTable	* symtbl_;
};

class Try: public Statement
{
public:
	Try(
		int start, int e, 
		Statement 		* sl, 
		SymbolTable 	* st,
		std::vector<CatchBlock *> * cbs = nullptr ):
		Statement(start,e), block_(sl), catchBlocks_(cbs),symtbl_(st)
		{}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

	void addCatchBlock( CatchBlock * );

private:
	Statement	* block_;
	std::vector<CatchBlock * > *	catchBlocks_;
	SymbolTable	* symtbl_;
};

class While: public Statement
{
public:
	While( 
		int start, int e, 
		Expr 				* con, 
		Statement 	* s,
		SymbolTable * st):
		Statement(start,e),
		cond_(con),
		statement_(s),
		symtbl_(st)
	{
	}

	While( 
		int start, int e, 
		VarDef 			* , 
		Statement 	* s,
		SymbolTable * st):
		Statement(start,e),
		statement_(s),
		symtbl_(st)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:

	Expr			* cond_;
	VarDef		* variable_;
	Statement	* statement_;
	SymbolTable	* symtbl_;
};

class Do: public Statement
{
public:
	Do( 
		int start, int e, 
		Expr 				* con, 
		Statement 	* s,
		SymbolTable * st):
		Statement(start,e),
		cond_(con),
		statement_(s),
		symtbl_(st)
	{
	}

	bool genCode( GenCodeContext & ) const final;
	const Type * semCheck( SemCheckContext & ) const final;

private:

	Expr			* cond_;
	Statement	* statement_;
	SymbolTable	* symtbl_;
};

#pragma once

#include <vector>
#include <string>

#include "opus.h"
#include "symbol.h"


class Expr;

enum class TID
{
	ERROR,
	UNKNOWN,

	AUTO,

	BOOL,

	C,
	CHAR,
	CLASS,

	DATE,
	DATETIME,
	DURATION,

	ENUM,

	F32, F64, F80,
	FUNCTION,

	GRAPH,

	HEAP,

	I0,  I1,  I2,  I3,  I4,  I5,  I6,  I7,  I8,  I9, 
	I10, I11, I12, I13, I14, I15, I16, I17, I18, I19,
	I20, I21, I22, I23, I24, I25, I26, I27, I28, I29,
	I30, I31, I32, I64=I0+64, I128=I0+128,
	INTERFACE,

	KEY_VALUE,

	LIST,
	LSTRING,
	LTSTRING,

	MAP,
	MMAP,
	MSET,
	MUTEX,

	N,
	N0,  N1,  N2,  N3,  N4,  N5,  N6,  N7,  N8,  N9, 
	N10, N11, N12, N13, N14, N15, N16, N17, N18, N19,
	N20, N21, N22, N23, N24, N25, N26, N27, N28, N29,
	N30, N31, N32, N64=N0+64, N128=N0+128,

	OBJECT,

	Q,

	R,
	REAL,
	REGEXP,

	SEMAPHORE,
	SET,
	STRING,

	TIME,

	U0,  U1,  U2,  U3,  U4,  U5,  U6,  U7,  U8,  U9, 
	U10, U11, U12, U13, U14, U15, U16, U17, U18, U19,
	U20, U21, U22, U23, U24, U25, U26, U27, U28, U29,
	U30, U31, U32, U64=U0+64, U128=U0+128,
	UNION,

	VECTOR,
	VOID,

	Z,
	Z0,  Z1,  Z2,  Z3,  Z4,  Z5,  Z6,  Z7,  Z8,  Z9, 
	Z10, Z11, Z12, Z13, Z14, Z15, Z16, Z17, Z18, Z19,
	Z20, Z21, Z22, Z23, Z24, Z25, Z26, Z27, Z28, Z29,
	Z30, Z31, Z32, Z64=Z0+64, Z128=Z0+128,
};

class Type: public Symbol
{
public:
	Type(const char * n = nullptr ):Symbol(n)
	{	
	}
	Type(const std::string & n ):Symbol(n)
	{	
	}
	virtual ~Type() {}

	virtual bool eqCompareTo( const Type * ) const = 0;
	virtual bool compareTo( const Type * ) const = 0;

	// Is the parameter type assignable to this
	virtual bool assignableTo( const Type * ) const = 0;

	virtual bool isNumeric() const	{ return false; }
	virtual bool isString() const 	{ return false; }
	virtual bool isDate() const 		{ return false; }
	virtual	bool isChar() const			{ return false; }
	virtual bool isBool() const			{ return false; }
	virtual bool isTime() const			{ return false; }
	virtual bool isDuration() const	{ return false; }

	virtual bool isList() const			{ return false; }
	virtual bool isQueue() const		{ return false; }
	virtual bool isRegExp() const		{ return false; }
	virtual bool isGraph() const		{ return false; }
	virtual bool isSet() const			{ return false; }
	virtual bool isMap() const			{ return false; }
	virtual bool isHeap() const			{ return false; }
	virtual bool isStack() const		{ return false; }

	virtual bool isFunction() const	{ return false; }

	virtual bool isMutex() const		{ return false; }
	virtual bool isSemaphore() const{ return false; }

	virtual bool isClass() const		{ return false; }
	virtual bool isUnion() const		{ return false; }
	virtual bool isRelation() const	{ return false; }
	virtual bool isEnum() const			{ return false; }

	virtual int	 rank() const				{ return -1; }
	virtual bool isSigned() const		{ return false; }

	virtual TID	tid() const = 0;

	static bool contains ( const Type *, const Type * );

	const std::vector<std::pair<const Type *, Expr * > > & templArgs() const { return templArgs_; }
	std::vector<std::pair<const Type *, Expr * > > & templArgs() { return templArgs_; }
	
private:
	std::vector<std::pair<const Type *, Expr * > > templArgs_;
};

class TypeSum : public Type
{
public:

	bool	contains( const Type * );
	void	add( const Type * );

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

private:
	std::vector<const Type *>	elements_;
};

class Nullable: public Type
{
public:
	Nullable( Type * b ):base_(b) 
	{
	}

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

private:
	const Type	* base_;
};

class UnknownType: public Type
{
public:
	UnknownType( const std::string & n ): Type( n ) {}

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const	{ return TID::UNKNOWN; }
};

extern UnknownType * unknownType;

class ErrorType: public Type
{
public:

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const { return TID::ERROR; }
};

extern ErrorType * errorType;

class Arg;

class FunctionType : public Type
{
public:
	FunctionType( int decls, const char * name, const Type * rt, std::vector<Arg *> * args );
	~FunctionType();

	bool eqCompareTo( const Type * ) const final;
	bool compareTo( const Type * ) const final;
	bool assignableTo( const Type * ) const final;

	const Type * returnType() const { return return_; }

	TID tid() const { return TID::FUNCTION; }

private:
	const Type * return_;
	std::vector<Arg *> * args_;
};

class KeyValueType : public Type
{
public:
	KeyValueType( const Type * kt, const Type * vt ): keyType_(kt), valueType_(vt) {}

	const Type * keyType() const		{ return keyType_; }
	const Type * valueType() const	{ return valueType_; }

	bool eqCompareTo( const Type * ) const final;
	bool compareTo( const Type * ) const final;
	bool assignableTo( const Type * ) const final;

	TID tid() const	{ return TID::KEY_VALUE; }

private:
	const Type * keyType_;
	const Type * valueType_;
};

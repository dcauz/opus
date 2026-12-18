#pragma once

#include <vector>
#include <string>

#include "opus.h"
#include "symbol.h"


class Expr;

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
};

extern UnknownType * unknownType;

class ErrorType: public Type
{
public:

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;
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

private:
	const Type * keyType_;
	const Type * valueType_;
};

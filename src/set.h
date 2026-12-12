#pragma once

#include "collection.h"
#include "value.h"


class SetType: public CollectionType
{
public:
	SetType( Type * ele=nullptr ):CollectionType(ele) {}

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;
};

class Set: public Value
{
public:
	Set( std::vector<Value *> * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::vector<Value *> * values_;
	SetType * type_;
};


class MSetType: public CollectionType
{
public:
	MSetType( Type * ele=nullptr ):CollectionType(ele) {}

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;
};

class Expr;

class MSet : public Value
{
public:
       MSet( std::vector<Expr *> && vals );
       ~MSet();

    virtual bool genCode( GenCodeContext & gcc ) const final;
    virtual const Type * semCheck( SemCheckContext & scc ) const final;

private:
       std::vector<Expr * > values_;
};

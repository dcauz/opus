#pragma once

#include "type.h"
#include "value.h"


class Expr;


class Vector : public Value
{
public:
	Vector( std::vector<Expr *> && vals );
	~Vector();

    virtual bool genCode( GenCodeContext & gcc ) const final;
    virtual const Type * semCheck( SemCheckContext & scc ) const final;

private:
	std::vector<Expr * > values_;
};

class VectorType : public Type
{
public:
	VectorType( const Type * et, std::vector<Expr *> & dims ):eleType_(et), dims_(dims) {}
	VectorType( const Type * et ):eleType_(et) {}

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	const std::vector<Expr *>	& dims() const	{ return dims_; }
	const Type	* eleType() const							{ return eleType_; }

	TID tid() const	{ return TID::VECTOR; }

private:
	const Type	* eleType_;
	std::vector<Expr *>	dims_;
};

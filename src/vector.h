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

private:
	Type	* eleType_;
};

#pragma once

#include <memory>
#include "opus.h"
#include "type.h"
#include "value.h"


class Real;


class Complex: public Value
{
public:
	Complex(Value * r, Value * i );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	Value	* re_;
	Value	* im_;
};

class ComplexType: public Type
{
public:

	ComplexType( const Type * base = nullptr ): base_(base) {}

	bool ordered( ) const override 	{ return false; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	bool isNumeric() const final { return true; }

	const static int RANK = 1000;

	TID tid() const	{ return TID::C; }
private:
	const Type	*	base_;
};

extern ComplexType	* complexType;

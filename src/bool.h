#pragma once

#include "type.h"
#include "value.h"


class Bool: public Value
{
public:
	Bool( bool b ): value_(b) {}

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	bool value_;
};


class BoolType: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		TID tid() const	{ return TID::BOOL; }
};

extern BoolType *	boolType;

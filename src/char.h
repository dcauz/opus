#pragma once

#include "type.h"
#include "value.h"


class Char : public Value
{
public:
	Char( char c ): c_(c) {}

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	char c_;
};

class CharType: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		TID tid() const	{ return TID::CHAR; }
};

extern CharType * charType;

#pragma once

#include "type.h"
#include "integer.h"


class Rational: public Value
{
public:
	Rational();
	Rational( char * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	Integer num_;
	Integer den_;
};

class RationalType: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		bool isNumeric() const final { return true; }

		static const int RANK = 800;

		int rank() const final { return RANK; }

		TID tid() const { return TID::Q; }
};


extern RationalType * rationalType;

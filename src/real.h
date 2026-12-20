#pragma once

#include "value.h"



class Real: public Value
{
public:

	Real( );
	Real( int i );
	Real( int64_t l );
	Real( double d );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:

	enum Form
	{	
		INT,
		LONG,
		INTEGER,
		RATIONAL,
		DOUBLE,
		MULTI_TERM
	};	
	
	Form form_;
	union
	{
		int i_;
		int64_t l_;
		double d_;
	};
};


class E: public Real
{
public:

};

class Gamma: public Real
{
public:

};

class Phi: public Real
{
public:

};

class Pi: public Real
{
public:

};

class RealType: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		bool isNumeric() const final { return true; }

		static const int RANK = 900;

		int	rank() const override { return RANK; }

		TID tid() const { return TID::REAL; }

private:
	//Expr * value_;	
};

extern RealType * realType;

#pragma once

#include "type.h"
#include "value.h"


class Float32: public Value
{
public:
	Float32( float f ): value_(f) {}

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	float value_;
};

class Float64: public Value
{
public:
	Float64( double d ): value_(d) {}

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	double value_;
};

class Float80: public Value
{
public:
	Float80( __float80 d ): value_(d) {}

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	__float80 value_;
};

class Nan : public Value
{
public:

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;
};

class Inf : public Value
{
public:

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;
};

///////////////////////////////////////////////////////////////////////////////

class Float32Type: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		bool isNumeric() const final { return true; }

		TID tid() const { return TID::F32; }
};

extern Float32Type * float32Type;

class Float64Type: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		bool isNumeric() const final { return true; }
		TID tid() const { return TID::F64; }
};

extern Float64Type * float64Type;

class Float80Type: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		bool isNumeric() const final { return true; }
		TID tid() const { return TID::F80; }
};

extern Float80Type * float80Type;

// TODO: Float128
// TODO: Float256

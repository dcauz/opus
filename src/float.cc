
#include "opus.h"
#include "complex.h"
#include "float.h"
#include "integer.h"
#include "rational.h"
#include "real.h"


Float32Type	*	float32Type(new Float32Type);
Float64Type	*	float64Type(new Float64Type);
Float80Type	*	float80Type(new Float80Type);

////////////////////////////////////////////

bool Float32::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Float32::semCheck( SemCheckContext & ) const
{
	return float32Type;
}

bool Float32Type::eqCompareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float32Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool Float32Type::compareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float32Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool Float32Type::assignableTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float32Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

////////////////////////////////////////////

bool Float64::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Float64::semCheck( SemCheckContext & ) const
{
	return float64Type;
}

bool Float64Type::eqCompareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool Float64Type::compareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool Float64Type::assignableTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

////////////////////////////////////////////

bool Float80::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Float80::semCheck( SemCheckContext & ) const
{
	return float80Type;
}

bool Float80Type::eqCompareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float80Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool Float80Type::compareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float80Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool Float80Type::assignableTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float80Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

////////////////////////////////////////////

bool Nan::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Nan::semCheck( SemCheckContext & ) const
{
	return float80Type;
}

////////////////////////////////////////////

bool Inf::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Inf::semCheck( SemCheckContext & ) const
{
	return float80Type;
}


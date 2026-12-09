
#include "opus.h"
#include "complex.h"
#include "float.h"
#include "integer.h"
#include "rational.h"
#include "real.h"
#include <stdexcept>


Complex::Complex( Value * r, Value * i): re_(r), im_(i)
{
}

bool Complex::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Complex::semCheck( SemCheckContext & ) const
{
	TODO // semCheck
	return errorType;
}

bool ComplexType::eqCompareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool ComplexType::compareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool ComplexType::assignableTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

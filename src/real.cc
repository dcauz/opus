
#include "opus.h"
#include "complex.h"
#include "float.h"
#include "integer.h"
#include "rational.h"
#include "real.h"


RealType	* realType { new RealType() };

/////////////////////////////////////////////////////////

Real::Real():form_(INT), i_(0)
{
}

Real::Real(int i):form_(INT), i_(i)
{
}

Real::Real(int64_t l):form_(LONG), l_(l)
{
}

Real::Real(double d):form_(RATIONAL),d_(d)
{
}

bool Real::genCode( GenCodeContext & ) const
{
 TODO // genCode
	return false;
}

const Type * Real::semCheck( SemCheckContext & ) const
{
	return realType;
}

bool RealType::eqCompareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool RealType::compareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool RealType::assignableTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}


#include <cstring>
#include "opus.h"
#include "complex.h"
#include "float.h"
#include "integer.h"
#include "rational.h"
#include "real.h"


RationalType	* rationalType;


Rational::Rational()
{
}

Rational::Rational( char * r )
{
	char * d = strchr(r, '.' );

	if( d )
	{
		size_t len = strlen(d+1);
		memmove( d, d+1, len );
		num_ = Integer(r,d);

		d = new char[len+2];
		d[0] = '1';
		memset( d+1, '0', len );
		d[len+1] = 0;

		den_ = Integer(d,d+strlen(d));

		TODO // num / GCD, den / GCD
	}
	else
	{
		num_ = Integer(r, r+strlen(r));
		den_ = Integer(1);
	}
}

bool Rational::genCode( GenCodeContext & ) const
{
TODO // genCode
	return false;
}

const Type * Rational::semCheck( SemCheckContext & ) const
{
TODO // semCheck
	return errorType;
}

bool RationalType::eqCompareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool RationalType::compareTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

bool RationalType::assignableTo( const Type * t ) const
{
	return (nullptr != dynamic_cast<const ComplexType *>(t) ) ||
		(nullptr != dynamic_cast<const Float64Type *>(t) ) ||
		(nullptr != dynamic_cast<const IntegerType *>(t) ) ||
		(nullptr != dynamic_cast<const RationalType *>(t) ) ||
		(nullptr != dynamic_cast<const RealType *>(t) );
}

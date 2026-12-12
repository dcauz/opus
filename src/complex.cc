#include "opus.h"
#include "complex.h"
#include "float.h"
#include "integer.h"
#include "rational.h"
#include "real.h"

#include <stdexcept>


ComplexType	* complexType { new ComplexType() };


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
	return complexType;
}

bool ComplexType::eqCompareTo( const Type * t ) const
{
	return t->isNumeric() || (nullptr != dynamic_cast<const ComplexType *>(t) );
}

bool ComplexType::compareTo( const Type * t ) const
{
	return t->isNumeric() || (nullptr != dynamic_cast<const ComplexType *>(t) );
}

bool ComplexType::assignableTo( const Type * t ) const
{
	return t->isNumeric() || (nullptr != dynamic_cast<const ComplexType *>(t) );
}

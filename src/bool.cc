
#include "opus.h"
#include "bool.h"


BoolType * boolType(new BoolType);

//////////////////////////////////////////

bool Bool::genCode( GenCodeContext & ) const
{
	TODO	// genCode
	return false;
}

const Type * Bool::semCheck( SemCheckContext & ) const
{
	return boolType;
}

bool BoolType::eqCompareTo( const Type * t ) const
{
	return dynamic_cast<const BoolType *>(t) != nullptr;
}

bool BoolType::compareTo( const Type * )  const
{
	return false;
}

bool BoolType::assignableTo( const Type * t ) const
{
	return dynamic_cast<const BoolType *>(t) != nullptr;
}

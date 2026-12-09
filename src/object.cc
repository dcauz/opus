#include "object.h"


ObjectType	objectType;

bool ObjectType::eqCompareTo( const Type * ) const
{
	return true;
}

bool ObjectType::compareTo( const Type * )  const
{
	return true;
}

bool ObjectType::assignableTo( const Type * ) const
{
	return true;
}

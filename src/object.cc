#include "object.h"


ObjectType	objectType;


bool ObjectType::compareTo( const Type * )  const
{
	return true;
}

bool ObjectType::assignableTo( const Type * ) const
{
	return true;
}

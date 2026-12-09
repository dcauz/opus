#include "auto.h"


AutoType	autoType;

bool AutoType::eqCompareTo( const Type * ) const
{
	return true;
}

bool AutoType::compareTo( const Type * )  const
{
	return true;
}

bool AutoType::assignableTo( const Type * ) const
{
	return true;
}

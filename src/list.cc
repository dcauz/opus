#include "list.h"


bool ListType::eqCompareTo( const Type * ) const 
{
PENTER
	TODO
	return false;
}

bool ListType::compareTo( const Type * ) const
{
PENTER
	TODO
	return false;
}

bool ListType::assignableTo( const Type * ) const
{
PENTER
	TODO
	return false;
}


List::List( Type *, std::vector<Value *> * )
{
PENTER
	TODO
}

bool List::genCode( GenCodeContext & ) const
{
PENTER
	TODO
	return false;
}

Type * List::semCheck( SemCheckContext & ) const
{
PENTER
	TODO
	return nullptr;
}

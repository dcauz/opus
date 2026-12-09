#include "list.h"


bool ListType::eqCompareTo( const Type * ) const 
{
	TODO
	return false;
}

bool ListType::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool ListType::assignableTo( const Type * ) const
{
	TODO
	return false;
}


List::List( Type *, std::vector<Value *> * )
{
	TODO
}

bool List::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

Type * List::semCheck( SemCheckContext & ) const
{
	TODO
	return nullptr;
}

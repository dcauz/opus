
#include "opus.h"
#include "void.h"


VoidType * voidType( new VoidType );

//////////////////////////////////////////////////


bool Null::genCode( GenCodeContext & ) const
{
// TODO: genCode
	return true;
}

const Type * Null::semCheck( SemCheckContext & ) const
{
	return voidType;
}

bool VoidType::compareTo( const Type * )  const
{
	return false;
}

bool VoidType::assignableTo( const Type * ) const
{
	return false;
}

#include "value.h"
#include "expr.h"


bool FunctionRef::genCode( GenCodeContext & ) const 
{
	TODO
	return false;
}

const Type * FunctionRef::semCheck( SemCheckContext & ) const
{
	TODO
	return nullptr;
}

///////////////////////////////////////////////////////////////////////////////

bool VariableRef::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * VariableRef::semCheck( SemCheckContext & ) const
{
	TODO
	return nullptr;
}

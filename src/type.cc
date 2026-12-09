#include "type.h"
#include "statement.h"


ErrorType *	errorType(new ErrorType);

bool Nullable::eqCompareTo( const Type * ) const
{	
	TODO // comp/assign
	return false;
}

bool Nullable::compareTo( const Type * ) const
{	
	TODO // comp/assign
	return false;
}

bool Nullable::assignableTo( const Type * ) const
{	
	TODO // comp/assign
	return false;
}


bool UnknownType::eqCompareTo( const Type * ) const
{	
	return false;
}

bool UnknownType::compareTo( const Type * ) const
{	
	return false;
}

bool UnknownType::assignableTo( const Type * ) const
{	
	return false;
}


bool ErrorType::eqCompareTo( const Type * ) const
{	
	return false;
}

bool ErrorType::compareTo( const Type * ) const
{	
	return false;
}

bool ErrorType::assignableTo( const Type * ) const
{	
	return false;
}


FunctionType::FunctionType( 
	int , 
	const char * n,
	Type * rt, 
	std::vector<Arg *> * args ): Type(n), return_(rt), args_(args)
{
}

FunctionType::~FunctionType()
{
}

bool FunctionType::eqCompareTo( const Type * ) const
{
	TODO
	return false;
}

bool FunctionType::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool FunctionType::assignableTo( const Type * ) const
{
	TODO
	return false;
}

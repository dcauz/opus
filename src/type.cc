#include "type.h"
#include "statement.h"
#include "complex.h"
#include "real.h"
#include "rational.h"
#include "integer.h"


ErrorType *	errorType(new ErrorType);

///////////////////////////////////////////////////////////////////////////////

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

///////////////////////////////////////////////////////////////////////////////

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

///////////////////////////////////////////////////////////////////////////////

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

///////////////////////////////////////////////////////////////////////////////

FunctionType::FunctionType( 
	int , 
	const char * n,
	const Type * rt, 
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

///////////////////////////////////////////////////////////////////////////////

bool	TypeSum::contains( const Type * t )
{
	TODO
	return false;
}

void	TypeSum::add( const Type * t )
{
	TODO
}

bool TypeSum::eqCompareTo( const Type * ) const
{
	TODO
	return false;
}

bool TypeSum::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool TypeSum::assignableTo( const Type * ) const
{
	TODO
	return false;
}

///////////////////////////////////////////////////////////////////////////////

bool KeyValueType::eqCompareTo( const Type * ) const
{
	TODO
	return false;
}

bool KeyValueType::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool KeyValueType::assignableTo( const Type * ) const
{
	TODO
	return false;
}

///////////////////////////////////////////////////////////////////////////////

// Returns true if t1 contains t2
// ie. The set of values associated with t1 contains the set of values
// associated with t2
//
bool contains ( const Type * t1, const Type * t2 )
{
	if( t1->isNumeric() && t2->isNumeric() )
	{
		int t1Rank = t1->rank();
		int t2Rank = t2->rank();
		
		// If t2 is Complex, then it is not contained
		// in any other numeric type.
		if( t2Rank == ComplexType::RANK )
			return false;
		else if( t1Rank == ComplexType::RANK )
			return true;

		// Special case: If t2 is i0 or u0, then it is contained
		// in t1 if t1 is not also i0 or u0
		if( t2Rank == 0 )
				return t1Rank > 0;

		bool t1Signed = t1->isSigned();
		bool t2Signed = t2->isSigned();

		if( t1Signed )
				return t1Rank > t2Rank;
		else
				return t1Rank > t2Rank;
	}
	else if( t1->isDate() && t2->isDate() )
	{
			
	}
  else if( t1->isList() && t2->isList())
	{
TODO
	}
  else if( t1->isQueue() && t2->isQueue() )
	{
TODO
	}
  else if( t1->isGraph() && t2->isGraph() )
	{
TODO
	}
  else if( t1->isSet() && t2->isSet() )
	{
TODO
	}
  else if( t1->isMap() && t2->isMap() )
	{
TODO
	}
  else if( t1->isHeap() && t2->isHeap() )
	{
TODO
	}
  else if( t1->isStack() && t2->isStack() )
	{
TODO
	}
  else if( t1->isFunction() && t2->isFunction() )
	{
TODO
	}

/* 
	Never contained in another type:

	char
  class
	bool
  duration
  enum
  mutex
  regExp
  relation
  semaphore
	string
  time
  union
*/

	return false;
}

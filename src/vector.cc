#include "vector.h"
#include "expr.h"


Vector::Vector( std::vector<Expr *> && vals ): values_(vals) 
{
	for( Expr * e: values_ )
	{
printf( "%s:%d e %p\n", __FILE__, __LINE__, e );
	}
}

Vector::~Vector()
{
	for( Expr * e : values_ )
	{
printf( "%s:%d e %p\n", __FILE__, __LINE__, e );
		delete e;
	}
}

bool Vector::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Vector::semCheck( SemCheckContext & scc ) const
{
PENTER
	// Compute the type of the elements. If they have disjoint types
	// then a type sum is generated.
	//
	const Type	* eleType;
	for( auto e : values_ )
	{
		const Type	* eType = e->semCheck( scc );
		if( eType == errorType )
		{
TODO
		}
		else
		{
			// todo: handle different types
			eleType = eType;
		}
	}

	return new VectorType( eleType );
}

//////////////////////////////////////////////////////////

bool VectorType::eqCompareTo( const Type * ) const
{
PENTER
  TODO
  return false;
}

bool VectorType::compareTo( const Type * ) const
{
PENTER
  TODO
  return false;
}

bool VectorType::assignableTo( const Type * t ) const
{
PENTER
	const VectorType * in = dynamic_cast<const VectorType *>(t);
	if( in == nullptr )
		return false;

	if( !eleType_->assignableTo( in->eleType() ))
		return false;

	const std::vector<Expr *> & dims = in->dims();

	if(dims_.size() == 0 )
	{
		return true;
	}
	else if(dims_.size() == 1 )
	{
		if(dims.size() == 1 )
		{
TODO
		}
		else
		{
TODO
		}
	}
	else
	{
TODO
	}

  return false;
}


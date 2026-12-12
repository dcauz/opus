#include "vector.h"


Vector::Vector( std::vector<Expr *> && vals ): values_(vals) {}

Vector::~Vector()
{
	for( Expr * e : values_ )
		delete e;
}

bool Vector::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Vector::semCheck( SemCheckContext & ) const
{
	TODO
	return nullptr;
}

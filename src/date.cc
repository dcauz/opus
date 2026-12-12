#include "date.h"


DateType * dateType { new DateType() };


Date::Date( int y, int m, int d ):y_(y), m_(m), d_(d)
{
}

bool Date::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Date::semCheck( SemCheckContext & ) const
{
	return dateType;
}

///////////////////////////////////////////////////////////

bool DateType::eqCompareTo( const Type * ) const
{
	TODO
	return false;
}

bool DateType::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool DateType::assignableTo( const Type * t ) const
{
	return t->isDate();
}


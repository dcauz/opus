#include "time.h"


TimeType	* timeType { new TimeType() };


Time::Time( int h, int m, int s, int ms ):h_(h), m_(m), s_(s), ms_(ms)
{
}

bool Time::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Time::semCheck( SemCheckContext & ) const
{
	return timeType;
}

///////////////////////////////////////////////////////////

bool TimeType::eqCompareTo( const Type * ) const
{
	TODO
	return false;
}

bool TimeType::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool TimeType::assignableTo( const Type * t ) const
{
	return dynamic_cast<const TimeType *>(t) != nullptr;
}

#include "time.h"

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
	TODO
	return errorType;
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

bool TimeType::assignableTo( const Type * ) const
{
	TODO
	return false;
}

///////////////////////////////////////////////////////////

Hour::Hour( int h ):h_(h)
{
}

bool Hour::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Hour::semCheck( SemCheckContext & ) const
{
	TODO
	return errorType;
}

///////////////////////////////////////////////////////////

Minute::Minute( int m ):m_(m)
{
}

bool Minute::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Minute::semCheck( SemCheckContext & ) const
{
	TODO
	return errorType;
}

///////////////////////////////////////////////////////////

Second::Second( double s ):s_(s)
{
}

bool Second::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Second::semCheck( SemCheckContext & ) const
{
	TODO
	return errorType;
}

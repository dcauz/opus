#include "duration.h"


DurationType	* durationType { new DurationType() };


Duration::Duration( int d, int h, int m, int s, int ms ):
		d_(d),
		h_(h),
		m_(m),
		s_(s),
		ms_(ms)
{
}

uint64_t Duration::toUint64() const
{
	return (((d_*24 + h_)*60 + m_)*60 + s_)*1000000 + ms_;
}


bool DurationType::eqCompareTo( const Type * ) const
{
	TODO
	return false;
}

bool DurationType::compareTo( const Type * ) const
{
	TODO
	return false;
}

bool DurationType::assignableTo( const Type * t ) const
{
	return dynamic_cast<const DurationType *>(t) != nullptr;
}

///////////////////////////////////////////////////////////

Year::Year( int y ):y_(y)
{
}

bool Year::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Year::semCheck( SemCheckContext & ) const
{
	return durationType;
}

///////////////////////////////////////////////////////////

Month::Month( int m ):m_(m)
{
}

bool Month::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Month::semCheck( SemCheckContext & ) const
{
	return durationType;
}

///////////////////////////////////////////////////////////

Day::Day( int d ):d_(d)
{
}

bool Day::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Day::semCheck( SemCheckContext & ) const
{
	return durationType;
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
	return durationType;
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
	return durationType;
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
	return durationType;
}

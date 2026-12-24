#pragma once

#include "value.h"

#include <cstdint>


class Date : public Value
{
public:
	Date() {}
	Date( int y, int m, int d );
	Date( uint32_t u32 )
	{
		y_ = u32 >> 16;
		m_ = (u32 & 0x00ff) >> 8;
		d_ = u32 & 0x000f;
	}

	uint32_t	toUint32() const
	{
		return (y_ << 16) + (m_ << 8) + d_;
	}

	bool genCode( GenCodeContext & gcc ) const;
	const Type * semCheck( SemCheckContext & scc ) const;

private:
	unsigned short y_;
	unsigned char m_;
	unsigned char d_;
};

class DateType : public Type
{
public:

	bool ordered( ) const override		{ return true; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	bool isDate() const final { return true; }

	TID	tid() const	{ return TID::DATE; }
};

extern DateType	* dateType;

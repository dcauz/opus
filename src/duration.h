#pragma once

#include "type.h"

#include <cstdint>


class Duration
{
public:
	Duration( int d, int h, int m, int s, int ms );

	uint64_t	toUint64() const;

private:
	int d_;
	int h_;
	int m_;
	int s_;
	int ms_;
};

class DurationType: public Type
{
public:

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;
};

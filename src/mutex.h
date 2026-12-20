#pragma once

#include "type.h"


class Mutex
{
public:
		// TODO
};

class MutexType : public Type
{
public:

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const	{ return TID::MUTEX; }
};

#pragma once

#include "type.h"


class Semaphore
{
public:
		// TODO
};

class SemaphoreType : public Type
{
public:

	bool ordered( ) const override 	{ return false; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const { return TID::SEMAPHORE; }
};

#pragma once

#include "collection.h"


class DQueueType: public CollectionType
{
public:
	DQueueType( ):CollectionType() {}

	bool ordered( ) const override 	{ return false; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;
};

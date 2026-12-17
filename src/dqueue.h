#pragma once

#include "collection.h"


class DQueueType: public CollectionType
{
public:
	DQueueType( ):CollectionType() {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;
};

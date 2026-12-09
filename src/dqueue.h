#pragma once

#include "collection.h"


class DQueueType: public CollectionType
{
public:
	DQueueType( Type * ele ):CollectionType(ele) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;
};

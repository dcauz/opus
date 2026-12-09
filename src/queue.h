#pragma once

#include "collection.h"
#include "value.h"


class QueueType: public CollectionType
{
public:
	QueueType( Type * ele ):CollectionType(ele) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

};


class Queue : public Value
{
public:
	Queue( Type * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;
};

#pragma once

#include "collection.h"
#include "value.h"


class StackType: public CollectionType
{
public:
	StackType( Type * ele ):CollectionType(ele) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;
};


class Stack: public Value
{
public:
	Stack( Type * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;
};

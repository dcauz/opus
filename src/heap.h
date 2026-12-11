#pragma once

#include "collection.h"
#include "value.h"


class HeapType: public CollectionType
{
public:
	HeapType( Type * ele=nullptr ):CollectionType(ele) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

};


class Heap : public Value
{
public:
	Heap( Type * );

	bool genCode( GenCodeContext & gcc ) const override;
	Type * semCheck( SemCheckContext & scc ) const override;
};

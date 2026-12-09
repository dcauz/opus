#pragma once

#include "collection.h"
#include "value.h"


class MultisetType: public CollectionType
{
public:
	MultisetType( Type * ele ):CollectionType(ele) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;
};

class Multiset: public Value
{
public:
	Multiset( std::vector<Value * > * );

    bool genCode( GenCodeContext & gcc ) const override;
    const Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::vector<Value *> * values_;
	MultisetType *	type_;
};

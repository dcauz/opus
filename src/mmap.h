#pragma once

#include "collection.h"
#include "value.h"


class MultiMapType: public CollectionType
{
public:
	MultiMapType( Type * ele=nullptr ):CollectionType(ele) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;
};

class MultiMap: public Value
{
public:
	MultiMap( std::vector<Value *> * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::vector<Value *> * values_;
	MultiMapType * type_;
};

#pragma once

#include "collection.h"
#include "value.h"


class HeapType: public CollectionType
{
public:
	HeapType():CollectionType() {}

  bool eqCompareTo( const Type * ) const override;
  bool compareTo( const Type * ) const override;
  bool assignableTo( const Type * ) const override;

	TID tid() const	{ return TID::HEAP; }
};


class Heap : public Value
{
public:
	Heap( Type * );

	bool genCode( GenCodeContext & gcc ) const override;
	Type * semCheck( SemCheckContext & scc ) const override;
};

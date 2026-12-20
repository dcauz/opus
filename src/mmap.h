#pragma once

#include "collection.h"
#include "value.h"


class MMapType: public CollectionType
{
public:
	MMapType():CollectionType() {}

  bool eqCompareTo( const Type * ) const override;
  bool compareTo( const Type * ) const override;
  bool assignableTo( const Type * ) const override;

	TID tid() const	{ return TID::MMAP; }
};

class MMap: public Value
{
public:
	MMap( std::vector<Value *> * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::vector<Value *> * values_;
	MMapType * type_;
};

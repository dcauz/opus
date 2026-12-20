#pragma once

#include "collection.h"
#include "value.h"


class MapType: public CollectionType
{
public:
	MapType():CollectionType() {}

  bool eqCompareTo( const Type * ) const override;
  bool compareTo( const Type * ) const override;
  bool assignableTo( const Type * ) const override;

	TID tid() const	{ return TID::MAP; }
};

class Map: public Value
{
public:
	Map( std::vector<Value *> * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::vector<Value *> * values_;
	MapType	* type_;
};

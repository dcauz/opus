#pragma once

#include <list>
#include "opus.h"
#include "collection.h"
#include "value.h"


class ListType: public CollectionType
{
public:
	ListType( bool isD, const Type * ele = nullptr ):
	CollectionType(ele), isD_(isD) {}

  bool eqCompareTo( const Type * ) const override;
  bool compareTo( const Type * ) const override;
  bool assignableTo( const Type * ) const override;

	const Type * ele() const { return ele_; }

private:
	bool	isD_;
};

class List: public Value
{
public:
	List( Type *, std::vector<Value *> * = nullptr );

	bool genCode( GenCodeContext & gcc ) const override;
	Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::list<Value *> * values_;
	ListType	*	type_;
};

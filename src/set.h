#pragma once

#include "collection.h"
#include "value.h"


class SetType: public CollectionType
{
public:
	SetType():CollectionType() {}

	bool ordered( ) const override 	{ return true; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const { return TID::SET; }
};

class Set: public Value
{
public:
	Set( std::vector<Value *> * );

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	std::vector<Value *> * values_;
	SetType * type_;
};

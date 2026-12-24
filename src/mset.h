#pragma once

#include "collection.h"
#include "value.h"


class MSetType: public CollectionType
{
public:
	MSetType():CollectionType() {}

	bool ordered( ) const override 	{ return false; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const { return TID::MSET; }
};

class Expr;

class MSet : public Value
{
public:
       MSet( std::vector<Expr *> && vals );
       ~MSet();

    virtual bool genCode( GenCodeContext & gcc ) const final;
    virtual const Type * semCheck( SemCheckContext & scc ) const final;

private:
       std::vector<Expr * > values_;
};

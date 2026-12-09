#pragma once

#include "type.h"
#include "value.h"


class Null: public Value
{
public:

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;
};

class VoidType: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;
};


extern VoidType *	voidType;

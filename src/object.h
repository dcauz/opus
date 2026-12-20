#pragma once

#include "type.h"
#include "value.h"


class ObjectType: public Type
{
public:

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		bool isNumeric() const final { return true; }

		TID tid() const { return TID::OBJECT; }
};

class Object: public Value
{
public:

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;
};

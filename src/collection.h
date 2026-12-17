#pragma once

#include "opus.h"
#include "type.h"


class CollectionType: public Type
{
public:
	CollectionType( const Type * ele ):ele_(ele) {}

	const Type * ele() const { return ele_; }

protected:
	const Type * ele_;
};

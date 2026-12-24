#pragma once

#include "type.h"


class Graph
{
public:
		// TODO
};

class GraphType : public Type
{
public:

	bool ordered( ) const override { return true; }
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const	{ return TID::GRAPH; }
};

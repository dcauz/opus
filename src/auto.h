#pragma once

#include "type.h"

class AutoType : public Type
{
public:
	AutoType( const char * n = "" ): name_(n) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

private:
	std::string name_;
};

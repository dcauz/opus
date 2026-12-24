#pragma once

#include "type.h"

class AutoType : public Type
{
public:
	AutoType( const char * n = "" ): name_(n) {}

		bool ordered( ) const override 	{ return false; }
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

		TID tid() const { return TID::AUTO; }

private:
	std::string name_;
};

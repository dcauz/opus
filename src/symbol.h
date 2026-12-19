#pragma once

// Base class of all entries in a SymbolTable
class Symbol
{
public:
	Symbol( const char * n )
	{
		if( n != nullptr )
			name_ = n;
	}
	Symbol( const std::string & n ):name_(n) {}
	virtual ~Symbol() {}

	std::string & name() { return name_; }

private:
	std::string name_;
};

class Type;

class Variable: public Symbol
{
public:
	Variable( const Type * t, const char * n ):Symbol(n), type_(t) {}
	Variable( const std::string & n ):Symbol(n) {}

	virtual ~Variable() {}

	const Type	* type() const { return type_; }

private:
	const Type	* type_;
};

class Module: public Symbol
{
public:
	Module( const char * n ):Symbol(n) {}
	Module( const std::string & n ):Symbol(n) {}

	virtual ~Module() {}
};

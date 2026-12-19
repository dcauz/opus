#pragma once

#include "il.h"
#include "opus.h"
#include "statement.h"

#include <vector>
#include <string>


class Statement;
class SymbolTable;
class Type;


class Program
{
public:
	Program( const char * srcFile );
	~Program();

	std::vector<Statement *> & statements();
	std::vector<ILentity *>  & ilEntities();

	bool semCheck( SymbolTable * ) const;
	bool genCode();
	bool outputIL() const;

	std::vector<FunctionDeclaration::FuncAttrs>	& funcAttrs() 
	{ 
		return funcAttrs_;
	}

private:

	std::vector<Statement *> statements_;

	std::string	srcFile_;

	std::vector<ILentity *>	ilEntities_;
	std::vector<FunctionDeclaration::FuncAttrs>	funcAttrs_;
};

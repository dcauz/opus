#pragma once

#include <map>
#include <string>
#include <vector>

#include "opus.h"
#include "symbol.h"


class Type;					// builtin types, UDT (type, interface, union, enum)
class Variable;			// variables, arguments, template parameters
class FunctionType;	// functions, pure functions, operators, ctors, dtors
class Module;				// module
class EnumMember;		// enum member

///////////////////////////////////////////////////////
//
//  Symbol Table usage
//
//  Construct           Named   Parent Constructs
//  ---------------------------------------------------
//  Global module				No      None
//
//  atomic              No      ALL - Global
//	block								No			ALL - Global
//
//  class               Yes     ALL
//  enum                Yes     ALL
//  interface           Yes     ALL
//  type                Yes     ALL
//  union               Yes     ALL
//
//  function            No      ALL
//  pure function       No      ALL
//  operator            No      ALL
//  ctor                No      Class
//  dtor                No      Class
//
//  select              No      ALL
//
//  for                 No      ALL - Global
//  if - else           No      ALL - Global
//  switch              No      ALL - Global
//  try - catch         No      ALL - Global
//  while               No      ALL - Global

enum class ST_Type
{
	BLOCK,
	CATCH,
	CTOR,
	DTOR,
	ENUM,
	FOR,
	FUNCTION,
	GLOBAL,
	IF,
	SELECT,
	SWITCH,
	TRY,
	TYPE,
	WHILE,
};

class SymbolTable
{
private:
	const char * st2s( ST_Type st )
	{
		switch(st)
		{
		default:								return "error";
		case ST_Type::BLOCK:		return "block";
		case ST_Type::CATCH:		return "catch";
		case ST_Type::CTOR:			return "ctor";
		case ST_Type::DTOR:			return "dtor";
		case ST_Type::ENUM:			return "enum";
		case ST_Type::FOR:			return "for";
		case ST_Type::FUNCTION:	return "function";
		case ST_Type::GLOBAL:		return "global";
		case ST_Type::IF:				return "if";
		case ST_Type::SELECT:		return "select";
		case ST_Type::SWITCH:		return "switch";
		case ST_Type::TRY:			return "try";
		case ST_Type::TYPE:			return "type";
		case ST_Type::WHILE:		return "while";
		}
	}

public:
	SymbolTable( ST_Type t, SymbolTable * p = nullptr, const std::string & n  = "" ):type_(t), parent_(p), scopeName_(n)
	{
printf( "%s:%d ctor %p parent %p type %s name %s\n", __FILE__, __LINE__, this, p, st2s(t), n.c_str() );
	}
	~SymbolTable();

	bool	addType( Type * );
	bool	addVariable( Variable * );
	bool	addFunction( FunctionType  * );
	bool	addModule( Module * );
	bool	addEnumMember( EnumMember * );

	Symbol			* find( const std::string &, bool searchParents=true );

	Type				* findType( const std::string & );
	Variable		* findVariable( const std::string & );
	Module			* findModule( const std::string & );
	EnumMember	* findEnumMember( const std::string &);

	std::vector<FunctionType*>	findFunction( const std::string & );

	SymbolTable	* parent()		{ return parent_; }

private:
	SymbolTable	* parent_;
	
	std::map<std::string, Symbol *>	symbols_;

	std::string	scopeName_;	// module / type name
	ST_Type	type_;
};

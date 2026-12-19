#include "parser.h"
#include "token.h"

#include <stdexcept>


using namespace std;


/**
Syntax:

enum
		| ENUM NAME baseType '{' members '}'
		| ENUM NAME baseType ';'
		| ENUM NAME '{' members '}'

baseType
		: ':' type

members
		: members ',' member
		| member

member
		: NAME
		| NAME '=' expr
*/

bool Parser::parseEnum( Enum ** et )
{	
PENTER
	// Note that ENUM was already read
	*et = nullptr;

	Token	lval;
	lex( lval );

	int s = lval.line();

	if( !lval.isId() )
		throw std::runtime_error( "Expected name after enum keyword" );

	std::string name = lval.str();

	lex( lval );

	Type * base = nullptr;
	std::vector<Statement *> * sts = nullptr;

	if( lval.id() == ID::COLON )
	{
		lex( lval );
		if(!parseType( lval, &base, ETC::LBRACE, false ) )
		{
			return false;
		}
		else
		{
				if( lval.id() == ID::LBRACE )
					goto parseBody;
				else if( lval.id() == ID::SCOLON )
					goto parseDeclaration;
				else
					throw std::runtime_error( "Unexpected token found in enum definition");
		}
	}

	if( lval.id() == ID::LBRACE )
	{
parseBody:
		/****************************
		members
				: members ',' member
				| member

		member
				: NAME
				| NAME '=' expr
		*/

		SymTblStacker sts2( this, ST_Type::ENUM, name );

		while( true )
		{
			lex( lval );

			// name
			if( !lval.isId() )
				throw std::runtime_error( "Expected name after enum keyword" );
			string name = lval.str();

			Expr	* expr = nullptr;
			lex( lval );

			if( lval.id() == ID::ASSIGN )
			{
					lex( lval );

				if( !parseExpr( &expr, ETC::COMMA_RBRACE, STR::NONE, lval, 0, 0 ) )
				{
					return false;	
				}

				if( !sts )
					sts = new std::vector<Statement *>();
				sts->push_back( new EnumMember(0,0, name, expr ));

				if( lval.id() == ID::RBRACE )
				{
					*et = new Enum( s, lval.line(), name, base, currSymTbl, sts );
					return true;
				}
			}
			else if( lval.id() == ID::COMMA )
			{
				if( !sts )
					sts = new std::vector<Statement *>();
				sts->push_back(new EnumMember(0,0, name, expr ));
			}
			else if( lval.id() == ID::RBRACE )
			{
				if( !sts )
					sts = new std::vector<Statement *>();
				sts->push_back( new EnumMember(0,0, name, expr ));

				*et = new Enum( s, lval.line(), name, base, currSymTbl, sts );
				return true;
			}
			else
				throw std::runtime_error( "Expected token in enum definition" );
		}
	}
	else if( lval.id() == ID::SCOLON )
	{
parseDeclaration:
		*et = new Enum( 0, 0, name, base, currSymTbl, nullptr );
		return true;
	}

	return false;
}

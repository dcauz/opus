#include "parser.h"
#include "token.h"


/**
Syntax:

catchBlock
    : CATCH '(' variableDef ')' block
    | CATCH '(' DOT_DOT_DOT ')' block

*/
bool Parser::parseCatch( CatchBlock ** cb )
{
PENTER
	Token	lval;
	lex( lval );

	SymTblStacker sts( this, ST_Type::CATCH );

	if( lval.id() != ID::LPAREN )
	{
		parserError( "catch is not followed by ( character" );
		return false;
	}

	lex( lval );

	VarDef	* varDef = nullptr;
	if( lval.id() != ID::DOT_DOT_DOT )
	{
		bool rc = parseVariableDef( lval, ETC::RPAREN, &varDef );
		if(!rc)
			return false;
		if(lval.id() != ID::RPAREN)
		{
			parserError( "missing ) character in catch statement" );
			return false;
		}
	}
	else
	{
		Token	lval;
		lex( lval );
		if(lval.id() != ID::RPAREN)
		{
			parserError( "missing ) character in catch statement" );
			return false;
		}
	}

	// get statement
	Statement * statement;
    bool rc = parseStatement( &statement );

	if(rc)
		*cb = new CatchBlock( 0, 0, varDef, statement, currSymTbl );

	return rc;
}

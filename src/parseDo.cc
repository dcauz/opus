#include "parser.h"
#include "token.h"


/**
Syntax:

do
	: DO block WHILE '(' expr ')'

*/
bool Parser::parseDo( Do ** un )
{
PENTER
	Token lval;

	SymTblStacker sts( this, ST_Type::TRY );

	// get block
	Statement * statement;
	bool rc = parseStatement( &statement );

	if(rc)
	{
		// get WHILE
		lex( lval );
		if( lval.id() != ID::WHILE )
		{
			parserError( "do block is not followed by while" );
			return false;
		}

		// get (
		lex( lval );
		if( lval.id() != ID::LPAREN )
		{
			parserError( "do .. while is not followed by (" );
			return false;
		}

		// get expr
		Expr * ex;
		lex( lval );
		rc = parseExpr( &ex, ETC::RPAREN, STR::NONE, lval, 0, 0 );

		if( rc )
		{
			if( lval.id() != ID::RPAREN )
			{
				parserError( "do .. while statement is not terminated by )" );
				return false;
			}

			*un = new Do( 0, 0, ex, statement, currSymTbl );
		}
		else
			return rc;
	}

	return true;
}

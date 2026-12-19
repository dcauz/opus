#include "parser.h"


/**
Syntax:

switch
    | SWITCH '(' expr ')' block
    | SWITCH '(' variableDef ')' block
*/
bool Parser::parseSwitch( Switch ** sw )
{
PENTER
	Token val;
	lex( val );

	if( val.id() != ID::LPAREN )
	{
		parserError( "switch must be immediately followed by (" );
		return false;
	}

	SymTblStacker sts( this, ST_Type::SWITCH );

	// Get expr or varDef
	VarDef * varDef;
	Expr * expr;
	lex( val );
	bool rc = parseVarDefOrExpr( val, ETC::RPAREN, &varDef, &expr );

	if( !rc )
	{
		return false;
	}

	// ensure terminator is )
	if( val.id() != ID::RPAREN )
	{
		parserError( "switch clause is not terminated by ) character" );
		return false;
	}

	// get statement
	Statement * statement;
	rc = parseStatement( &statement );
	if(!rc)
	{
		return false;
	}

	if(varDef)
		*sw = new Switch( 0, 0, varDef, statement, currSymTbl );
	else
		*sw = new Switch( 0, 0, expr, statement, currSymTbl );

	return rc;
}

#include "parser.h"
#include "token.h"


/**
Syntax:

if
    : IF '(' expr ')' statement
    | IF '(' expr ')' statement ELSE statement
    | IF '(' variableDef ')' statement
    | IF '(' variableDef ')' statement ELSE statement

variableDef
    : type NAME '=' expr
    | declarators type NAME '=' expr
*/

bool Parser::parseIf( If ** i )
{
PENTER
	Token	lval;
	lex( lval );
	if( lval.id() != ID::LPAREN )
	{
		parserError( "catch is not followed by ( character" );
		return false;
	}

	SymTblStacker sts( this, ST_Type::IF );

	lex( lval );

	// Get expr or varDef
	VarDef * varDef;
	Expr * expr;
	bool rc = parseVarDefOrExpr( lval, ETC::RPAREN, &varDef, &expr );
	if( !rc )
	{
		return false;
	}

	// ensure terminator is )
	if( lval.id() != ID::RPAREN )
	{
		parserError( "if clause is not terminated by ) character" );
		return false;
	}
	
	// get statement
	Statement * istatement;
	rc = parseStatement( &istatement );
	if(!rc)
	{
		return false;
	}
	
  lex( lval );

	if( expr )
 	  *i = new If( 0, 0, expr, istatement, currSymTbl );
	else
	  *i = new If( 0, 0, varDef, istatement, currSymTbl );

	if( lval.id() == ID::ELSE )
	{
	    lex( lval );

		if( lval.id() == ID::LBRACE )
		{
		  Block * block;
		  if(!parseBlock( & block ))
		  {
		    dumpToken( __FILE__, __LINE__, lval );
				TODO
		  }

		  (*i)->addElse(block);
		  return true;
		}
		else if( lval.id() == ID::IF )
		{
			dumpToken( __FILE__, __LINE__, lval );
		  TODO
		}
		else
		{
		   ExprStatement * expr;
       if(!parseExprStatement( &expr, lval ))
		   {
					dumpToken( __FILE__, __LINE__, lval );
		     	TODO
		   }
		}

		return true;
	}
	else
	{
	  pushLookahead(lval);
	  return true;
	}
}

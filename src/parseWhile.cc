#include "parser.h"

bool Parser::parseWhile( While ** wStat )
{
PENTER

  Token token;

  lex( token );
  if( token.id() == ID::LPAREN )
  {

		SymTblStacker sts( this, ST_Type::WHILE );

    VarDef * vDef = nullptr;
    Expr  * expr = nullptr;

    lex( token );
    if( parseVarDefOrExpr( token, ETC::RPAREN, &vDef, &expr ))
    {
		  Statement * stmt;
		  if(parseStatement( &stmt ))
      {
        if(expr )
          *wStat = new While( token.line(), token.column(), expr, stmt, currSymTbl );
				else
          *wStat = new While( token.line(), token.column(), vDef, stmt, currSymTbl );
      }
      else
	  	{
		    dumpToken( __FILE__, __LINE__, token );
        TODO
	  	}
    }
    else
		{
      dumpToken( __FILE__, __LINE__, token );
      TODO
		}
  }
  else
  {
    dumpToken( __FILE__, __LINE__, token );
    TODO
  }

  return true;
}


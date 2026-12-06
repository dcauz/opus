#include "parser.h"


bool Parser::parseVariableDef( Token & token, ETC et, VarDef ** varDef )
{
PENTER
	enum State
	{
	  start,
	  typeSeen,
	  nameSeen,
	  assignSeen,
	} state = start;

    std::string name;
	bool finalSeen = false;
	bool refSeen = false;

	while(true)
	{
	  switch(state)
	  {
	  case start:
	  {
	    if(token.isTypeDecl())
			{
				Type * type;
   			if(!parseType( token, &type, ETC::COMMA_RPAREN, false ))
    		{
					dumpToken( __FILE__, __LINE__, token );
					TODO
    		}
		  	state = typeSeen;
			}
	    break;
	  }
	  case typeSeen:
	  {
			if( token.isId())
			{
		  	name = token.idLexium();
		  	state = nameSeen;
			}
			else
			{
		 		dumpToken( __FILE__, __LINE__, token );
		  	TODO
			}
  		lex( token );
	    break;
	  }
    case nameSeen:
	  {
	    if( token.id() == ID::ASSIGN )
      {
		  	state = assignSeen;
			}
			else if( token.id() == ID::COLON || token.id() == ID::RPAREN )
			{
		   	Type * type;
		   	*varDef = new VarDef( token.line(), token.column(), type, name.c_str(), 0 );
		   	return true;
			}
			else
			{
		  	dumpToken( __FILE__, __LINE__, token );
		  	TODO
			}
  		lex( token );
	    break;
	  }
	  case assignSeen:
	  {
	    Expr * expr;

			if(!parseExpr( &expr, et, STR::NONE, token, 0, 0 ))
			{
		 			dumpToken( __FILE__, __LINE__, token );
          TODO
			}
			else
			{
		  	Type * type;
		  	*varDef = new VarDef( token.line(), token.column(), type, name.c_str(), 0, expr );
		   	return true;
			}
      dumpToken( __FILE__, __LINE__, token );
      TODO
	    break;
	  }
	  }
	}

	return false;
}

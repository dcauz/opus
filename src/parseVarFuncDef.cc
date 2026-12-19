#include "parser.h"

#include <iostream>

using namespace	std;

// variableDef: modifiers* type optPointer optArrays optPointer optRef id optInit ;
// funcation:	modifiers* type optPointer optArrays optPointer optRef id ( optParams optDotDotDot ) { func-body }
//
// arrays
//	one or more of
//	[]
//	[ expr ]
//	[ expr-list ]
// 
// pointer
// 	one of
// 		* ^ #
//
// ref
// 		&
//
// init
//	 = expr
//
// params
//	 params , parm
//	 parm
//
// parm
//	 variableDef
//
// dotDotDot
//	 ...
//
bool Parser::parseVarFuncDef( Token & token, Definition ** def )
{
PENTER
	//int typeId;

	int s = token.line();

	enum State
	{
		start					 	= 0,

		typeSeen				= 2,
		idSeen					= 8,
		assSeen				 	= 9,
		exprSeen				= 10,

		lParenSeen			= 11,

		pTypeSeen			 	= 13,
		pIdSeen				 	= 19,
		pAssSeen				= 20,
		pExprSeen			 	= 21,

		dotDotDotSeen	 	= 22,

		rParenSeen			= 23,
	} state = start;

	std::string id;
	Token	type;
	Token	name;
	unsigned modifiers = 0;
	ID ptr = ID::NIL;
	ID aPtr = ID::NIL;
	bool	hasRef = false;

	Token	pType;
	Token	pName;
	unsigned pModifiers = 0;
	ID pPtr = ID::NIL;
	ID paPtr = ID::NIL;
	bool	pHasRef = false;
	//bool	pHasPtr = false;
	std::vector<Arg *> * args = nullptr;;
	Type	* returnType = nullptr;
	Type	* argT = nullptr;

	Expr 	* dim;

	while(true)
	{
// printf( "%s:%d VF START state %d\n", __FILE__, __LINE__, state );
// dumpToken( __FILE__, __LINE__, token );
		switch(state)
		{
		case start:
			// id may name a type ...
			if( token.isTypeDecl())
			{
				if(!parseType( token, &returnType, ETC::ID, false ))
				{
					dumpToken( __FILE__, __LINE__, token );
					TODO
				}
				state = typeSeen;
				pushLookahead( token );
			}
			else
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			break;

		case typeSeen:
			if( token.isId())
			{
				name = std::move(token);
				state = idSeen;
			}
			else
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			break;

		case idSeen:
			if( token.id() == ID::LPAREN )
			{
				// this is a function definition. set the return type
				state = lParenSeen;
				pushSymTbl( ST_Type::FUNCTION, name.str() );
			}
			else if( token.id() == ID::ASSIGN )
			{
				state = assSeen;
				Variable * var = new Variable( returnType, name.str() );
				currSymTbl->addVariable( var );
			}
			else if( token.id() == ID::SCOLON )
			{
				Variable * var = new Variable( returnType, name.str() );
				currSymTbl->addVariable( var );
				*def = new VarDef ( s, s, returnType, name.str() );
				return true;
			}
			else
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			break;

		case assSeen:
		{
 			Expr * expr;
			if( !parseExpr( &expr, ETC::SCOLON, STR::NONE, token, 0, 0 ) || token.id() != ID::SCOLON )
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			*def = new VarDef ( s, s, returnType, name.str(), expr );
			return true;
		}
		case exprSeen:
 			// ;
			dumpToken( __FILE__, __LINE__, token );
			TODO
			break;

		case lParenSeen:
			if( token.isTypeDecl() )
			{
				if(!parseType( token, &argT, ETC::COMMA_ID_ASSIGN, false ))
				{
					dumpToken( __FILE__, __LINE__, token );
					TODO
				}
				pushLookahead( token );
				state = pTypeSeen;
			}
			else
			{
				// Declaration only
				*def = new VarDef ( s, s, returnType, name.str() );
				return true;
			}
			break;

		case pTypeSeen:
 			// ptr lbracket id ref
			if( token.isId() )
			{
				pName = std::move(token);

				Variable * var = new Variable( argT, pName.str() );
				currSymTbl->addVariable( var );

				state = pIdSeen;
			}
			else
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			break;

		case pIdSeen:
			// todo: process param
			if( token.id() == ID::COMMA )
				state = lParenSeen;
			else if( token.id() == ID::RPAREN )
			{
				state = rParenSeen;
			}
			else if( token.id() == ID::DOT_DOT_DOT )
				state = dotDotDotSeen;
			else
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			break;

		case pAssSeen:
			// expr
			dumpToken( __FILE__, __LINE__, token );
			TODO
			break;

		case pExprSeen:
			// id , ) ...
			dumpToken( __FILE__, __LINE__, token );
			TODO
			break;

		case dotDotDotSeen:
			// )
			dumpToken( __FILE__, __LINE__, token );
			TODO
			break;

		case rParenSeen:
			// func-modifier
			if( token.id() == ID::LBRACE )
			{
				Block * body;
				if(!parseBlock( & body ))
				{
					dumpToken( __FILE__, __LINE__, token );
					TODO
				}
				else
				{
					*def = new FunctionDef(  s, -1, 0, returnType, name.str(), args, currSymTbl, body );
					popSymTbl();
					return true;
				}
			}
			else
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			break;
		}

//printf( "\n%s:%d VF UPDATED state %d\n\n", __FILE__, __LINE__, state );
		lex( token );
	}

	return false;
}

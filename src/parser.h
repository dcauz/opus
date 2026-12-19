#pragma once

#include "program.h"
#include "symtbl.h"
#include "token.h"

#include <map>
#include <stack>
#include <queue>


class Parser
{
public:
	Parser( const char * file ):
		lineNo(0),
		columnNo(0),
		typeSeen(false),
		inSelect(false),
		globalSymTbl_(new SymbolTable( ST_Type::GLOBAL )),
		program_(file),
		declarators_(0),
		selectNests_(0)
	{
		currSymTbl = globalSymTbl_;

		fh = fopen( file, "r" );
		charLookahead[0] = -1;
		charLookahead[1] = -1;

		cp = NULL;
		typeSeen = false;
	}
	~Parser()
	{
		fclose( fh );
	}

	void parse();

	void lex( Token & );

	bool reduce( int, int, ID );

	void pushSymTbl( ST_Type stt, const std::string & n = "" )
	{
		auto st = new SymbolTable( stt, currSymTbl, n );
		currSymTbl = st;
	}

	void popSymTbl()	
	{ 
		currSymTbl = currSymTbl->parent(); 
	}

	void populateGlobalSymTbl();

	Program	& program() { return program_; }


	char * cp;
	int  charLookahead[4];

	unsigned short lineNo;
	unsigned short columnNo;

	static const int MAX_LINE = 2028;
	char line[MAX_LINE];

	FILE * fh;

	bool typeSeen;
	bool inSelect;

	SymbolTable * globalSymTbl() { return globalSymTbl_; }

	SymbolTable	* currSymTbl;

	std::stack<std::string> classes;
	std::stack<Token>		opStack;
	std::stack<Expr *>		exprStack;

	void pushLookahead( Token & tok )	
	{ 
		lookahead.push(tok); 
	}

	void emplaceLookahead( unsigned short l, unsigned short c, ID id )
	{
		lookahead.emplace( l, c, id );
	}
	
	// Expression terminating characters
	enum class ETC
	{
		COMMA     = 1,      // e1 , e2 , ...
		COLON     = 2,      // e1 ? e2 : e3
		RPAREN    = 4,      // ( e1 )
		SCOLON    = 8,      // e ;
		LBRACE    = 16,     // {
		RBRACKET  = 32,     // ]
		BOR       = 64,     // | e |
		GT        = 128,    // >
		SRGHT     = 256,    // >>
		ID        = 512,    // identifier
		IMPLEMENT = 1024,
		EXTEND    = 2048,
		RBRACE    = 4096,   // }
		ASSIGN    = 8192,   // =
		LPAREN    = 16384,  // (

		COMMA_RPAREN   					= COMMA | RPAREN,
		COMMA_RBRACE   					= COMMA | RBRACE,
		COMMA_SCOLON   					= COMMA | SCOLON,
		COMMA_RBRACKET					= COMMA | RBRACKET,
		COMMA_GT     		  			= COMMA | GT,
		COMMA_COLON_LBRACE			= COMMA | COLON | LBRACE,
		COMMA_GT_SRGHT					= COMMA | GT | SRGHT,
		COMMA_ID_ASSIGN         = COMMA | ID | ASSIGN,

		SCOLON_RPAREN						= SCOLON | RPAREN,

		COMMA_SCOLON_LBRACE_IMPLEMENT	= COMMA | SCOLON | LBRACE | IMPLEMENT,
		COMMA_SCOLON_LBRACE_EXTEND    = COMMA | SCOLON | LBRACE | EXTEND,
	};

	// Select expression terminating reserved words
	enum class STR
	{
		NONE		= 0,

		FROM		= 1,
		WHERE		= 2,
		GROUP		= 4,
		HAVING	= 8,
		ORDER		= 16,
		OFFSET	= 32,
		FETCH  	= 64,
		ASC			= 128,
		DSC			= 256,
		ROWS		= 512,

		ORDER_OFFSET_FETCH	=	ORDER | OFFSET | FETCH,
		ORDER_FETCH					=	ORDER | OFFSET | FETCH,
		GROUP_HAVING_ORDER_OFFSET_FETCH
												= GROUP | HAVING | ORDER | OFFSET | FETCH,
		HAVING_ORDER_OFFSET_FETCH
												= HAVING | ORDER | OFFSET | FETCH,
		OFFSET_FETCH_ASC_DSC=	OFFSET | FETCH | ASC | DSC,
		OFFSET_FETCH				=	OFFSET | FETCH,
	};

private:

	SymbolTable	* globalSymTbl_;

	std::queue<Token> lookahead;

	Program		program_;

	unsigned	declarators_;
	int		selectNests_;

	void parserError( const char * );

	bool parseArgs( Token &, std::vector<Arg *> ** );
	bool parseExpr( Expr ** expr, ETC et, STR set, Token &, int = 0, int  = 0);
	bool parseSelect( Select **, ETC et );
	bool parseIdMapping( std::map<std::string,std::string> & mapping );
	bool parseColumnList( Token & token, Select * select );
	bool parseTableId( Token & token, ETC, Select * select, bool onTerm );
	bool parseGroupByColumns( Token & token, ETC, Select * select );
	bool parseSortByColumns( Token & token, ETC, Select * select );

	bool parseStatement( Statement ** );
	bool parseType( Token &, Type **, ETC et, bool );
	bool parseTypeParams( std::vector<TemplateParam *> ** );
	bool parseVarDefOrExpr( Token & , ETC, VarDef ** variableDef, Expr ** initExpr );
	bool parseVariableDef( Token & token, ETC et, VarDef ** variableDef );

	bool parseBlock( Block ** );
	bool parseBreak( Break ** );
	bool parseCase( Case ** );
	bool parseCatch( CatchBlock ** );
	bool parseClass( Class ** );
	bool parseContinue( Continue ** );
	bool parseDefault( Default ** );
	bool parseDo( Do ** );
	bool parseEnum( Enum **);
	bool parseExprStatement( ExprStatement **, Token & );
	bool parseFor( For ** );
	bool parseIf( If ** );
	bool parsePureFunction( PureFuncDef ** );
	bool parseRelation(  Relation ** );
	bool parseReturn(  Return ** );
	bool parseSwitch( Switch ** );
	bool parseTry( Try ** );
	bool parseVarFuncDef( Token & token, Definition ** def );
	bool parseWhile( While ** );

	bool nextToken( Token & tok );
	bool isFloat( __uint128_t v, Token & tok );
	bool isNumber( char c, Token & tok );
	bool isInteger( Token & tok );
	void isDatetime(Token & tok );
	void isTime( Token & tok );
	bool isRegexp( Token & tok );

	enum Stype
	{
  	NULL_TERM,
  	LEN_PRE,
  	LEN_PRE_NULL_TERM,
  	REG_EXP
	};
	void isString( Token & tok, Stype stype );


	static bool isTerminateChar( ID, ETC );
	static bool isTerminateWord( const char *, STR );
	inline bool notIn( ETC e, ETC s ) { return ((int)e & (int)s) == 0; }
};

struct SymTblStacker
{
	SymTblStacker( Parser * that, ST_Type stt, const std::string name = "" )
	{
		that->pushSymTbl( stt, name );
	}
	~SymTblStacker()
	{
		that->popSymTbl();
	}

	Parser * that;
};


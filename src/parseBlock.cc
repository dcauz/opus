#include "parser.h"
#include <vector>


using namespace std;


/**
Syntax:

block
	: '{' '}'
	| '{' statements '}'

statements
	: statements statement
	| statement

*/
bool Parser::parseBlock( Block ** block )
{
PENTER
	// The { character is already read

	bool rc = true;

	vector<Statement *> * statements = new vector<Statement *>();

	SymTblStacker sts( this, ST_Type::BLOCK );

	while(rc)
	{
		Statement * statement;
		rc = parseStatement( &statement );

		// add it to the block statement
		if(rc)
		{
			// If we have reached the end of the block 
			if( statement == nullptr )
				break;

			statements->push_back(statement);
SNAT
		}	
	}

	if(rc)
	{
		*block = new Block( 0, 0, currSymTbl, statements );
SNAT
	}
	
	return rc;
}

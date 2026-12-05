
#include "parser.h"
#include "statement.h"


/**
Syntax:

	class ID[params][extendsOrImplements]
	{
		classBody
	}

params
		< nameList >

extendsOrImplements
	ext
	ext impl
	impl
	impl ext

ext
	extend classIdList

impl
	implement interfaceIdList

classIdList
	CLASS_NAME
	CLASS_NAME < typeList >

interfaceIdList
	INTERFACE_NAME
	INTERFACE_NAME < typeList >

*/

bool Parser::parseClass( Class ** clazz )
{
PENTER
	Token token;

	std::string name;
	int line;
	int column;
	std::vector<TemplateParam *> * tempParams;

	lex(token);
	if( token.isId() )
	{
		name = token.idLexium();
		line = token.line();
		column = token.column();
		*clazz = new Class( line, column, name, nullptr, nullptr, nullptr );
		currSymTbl->addType( *clazz );

		lex(token);
		if( token.id() == ID::LT )
		{
			if(!parseTypeParams( &tempParams ))
			{
				dumpToken( __FILE__, __LINE__, token );
				TODO
			}
			lex(token);
		}
	}
	else
	{
		dumpToken( __FILE__, __LINE__, token );
		TODO
	}

	while(true)
	{
		if( token.is_extend() )
		{
			while( true )
			{
				Type	* bases;
				lex(token);
				if(!parseType( token, &bases, ETC::SCOLON_LBRACE_IMPLEMENT ) )
				{
					dumpToken( __FILE__, __LINE__, token );
					TODO
				}

				if( token.id() != ID::GT )
				{
						break;
				}
				else
				{
						lex(token);
						if( token.id() != ID::COMMA )
						{
							break;
						}
				}
			}			
		}
		else if( token.is_implement() )
		{
			while(true)
			{
				Type	* interfaces;
				lex(token);
				if(!parseType( token, &interfaces, ETC::SCOLON_LBRACE_EXTEND ) )
				{
					dumpToken( __FILE__, __LINE__, token );
					TODO
				}
				if( token.id() != ID::GT )
				{
						break;
				}
				else
				{
						lex(token);
						if( token.id() != ID::COMMA )
						{
							break;
						}
				}
			}
		}
		else if( token.id() == ID::LBRACE )
		{
			Block * block;			
			if( parseBlock( &block ) )
			{
				return true;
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

	return false;
}


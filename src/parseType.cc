#include "parser.h"
#include "token.h"
#include "auto.h"
#include "bool.h"
#include "char.h"
#include "complex.h"
#include "date.h"
#include "datetime.h"
#include "duration.h"
#include "float.h"
#include "graph.h"
#include "heap.h"
#include "list.h"
#include "object.h"
#include "map.h"
#include "mmap.h"
#include "mutex.h"
#include "rational.h"
#include "regex.h"
#include "semaphore.h"
#include "set.h"
#include "mset.h"
#include "string.h"
#include "time.h"
#include "vector.h"
#include "void.h"

#include <stdexcept>
#include <vector>


/**
Type syntax:

typeDecl
	: modifiers type 
	| modifiers type dims
	| modifiers type pointerMods
	| modifiers type dims pointerMods
	| modifiers type ( params )
	| modifiers type dims( params )
	| modifiers type pointerMods( params )
	| modifiers type dims pointerMods ( params )
	: modifiers type tempArgs 
	| modifiers type tempArgs dims
	| modifiers type tempArgs pointerMods
	| modifiers type tempArgs dims pointerMods
	| modifiers type tempArgs ( params )
	| modifiers type tempArgs dims( params )
	| modifiers type tempArgs pointerMods( params )
	| modifiers type tempArgs dims pointerMods ( params )

modifiers
	: atomic
	| final      
	| inline    
	| mutable  
	| private 
	| pbblic 
	| pure  
	| thread_local 

type
	: builtInType
	| userDefinedTypeName

pointerMod
	: ?				// voidable
	| *				// unique pointer
	| **			// shared pointer
	| +				// weak pointer
	| ? &			// voidable
	| * &			// unique pointer
	| ** &		// shared pointer
	| + &			// weak pointer
	| &				// reference

params 
	: params ',' paramType
	| paramType

paramType
	: type paramName
	| type

dims
	: dims '[' ']'
	| dims '[ dimList ']'
	| '[' ']'
	| '[ dimList ']'

dimList
	: dimList ',' expr
	| expr
	| ','

contexts
	- variable / function definition  (must be followed by ID)
	- class extend / implement        (must be followed by ; or { )
	- ctor call                       (must be followed by ( )
*/

static Type * getType( Token & token )
{
	Type	* type = nullptr;

	switch(token.id())
	{
	default:
 		dumpToken( __FILE__, __LINE__, token );
		TODO

	case ID::AUTO:	type = new AutoType();		break;

	case ID::BOOL:	type = new BoolType();		break;

	case ID::C:			type = new ComplexType();	break;
	
	case ID::CHAR:	type = new CharType();		break;

	case ID::DATE:	type = new DateType();		break;
	case ID::DATETIME:type = new DatetimeType();break;
	case ID::DLIST:	type = new ListType(true);break;

	case ID::DQUEUE: dumpToken( __FILE__, __LINE__, token ); TODO break;
	case ID::DURATION:type = new DurationType(); break;

	case ID::F32:		type = new Float32Type();	break;
	case ID::F64:		type = new Float64Type();	break;
	case ID::F80:		type = new Float80Type();	break;

	case ID::GRAPH:	type = new GraphType();	break;
	case ID::HEAP:	type = new HeapType();	break;

	case ID::I0: 		type = new InType<0>();   break;
	case ID::I1: 		type = new InType<1>();   break;
	case ID::I2: 		type = new InType<2>();   break;
	case ID::I3: 		type = new InType<3>();   break;
	case ID::I4: 		type = new InType<4>();   break;
	case ID::I5: 		type = new InType<5>();   break;
	case ID::I6: 		type = new InType<6>();   break;
	case ID::I7: 		type = new InType<7>();   break;
	case ID::I8: 		type = new InType<8>();   break;
	case ID::I9:		type = new InType<9>();   break;
	case ID::I10:		type = new InType<10>();  break;
	case ID::I11:		type = new InType<11>();  break;
	case ID::I12:		type = new InType<12>();  break;
	case ID::I13:		type = new InType<13>();  break;
	case ID::I14:		type = new InType<14>();  break;
	case ID::I15:		type = new InType<15>();  break;
	case ID::I16:		type = new InType<16>();  break;
	case ID::I17:		type = new InType<17>();  break;
	case ID::I18:		type = new InType<18>();  break;
	case ID::I19:		type = new InType<19>();  break;
	case ID::I20:		type = new InType<20>();  break;
	case ID::I21:		type = new InType<21>();  break;
	case ID::I22:		type = new InType<22>();  break;
	case ID::I23:		type = new InType<23>();  break;
	case ID::I24:		type = new InType<24>();  break;
	case ID::I25:		type = new InType<25>();  break;
	case ID::I26:		type = new InType<26>();  break;
	case ID::I27:		type = new InType<27>();  break;
	case ID::I28:		type = new InType<28>();  break;
	case ID::I29:		type = new InType<29>();  break;
	case ID::I30:		type = new InType<30>();  break;
	case ID::I31:		type = new InType<31>();  break;
	case ID::I32:		type = new InType<32>();  break;
	case ID::I64:		type = new InType<64>();  break;
	case ID::I128:	type = new InType<128>(); break;

	case ID::LSTRING:	type = new LStringType();	break;
	case ID::LTSTRING:type = new LTStringType();	break;
	case ID::MAP:		type = new MapType();	break;
	case ID::MMAP:	type = new MMapType();	break;
	case ID::MUTEX:	type = new MutexType();	break;

	case ID::N:			type = new NaturalType();	break;
	case ID::N0: 		type = new NnType<0>();   break;
	case ID::N1: 		type = new NnType<1>();   break;
	case ID::N2: 		type = new NnType<2>();   break;
	case ID::N3: 		type = new NnType<3>();   break;
	case ID::N4: 		type = new NnType<4>();   break;
	case ID::N5: 		type = new NnType<5>();   break;
	case ID::N6: 		type = new NnType<6>();   break;
	case ID::N7: 		type = new NnType<7>();   break;
	case ID::N8: 		type = new NnType<8>();   break;
	case ID::N9:		type = new NnType<9>();   break;
	case ID::N10:		type = new NnType<10>();  break;
	case ID::N11:		type = new NnType<11>();  break;
	case ID::N12:		type = new NnType<12>();  break;
	case ID::N13:		type = new NnType<13>();  break;
	case ID::N14:		type = new NnType<14>();  break;
	case ID::N15:		type = new NnType<15>();  break;
	case ID::N16:		type = new NnType<16>();  break;
	case ID::N17:		type = new NnType<17>();  break;
	case ID::N18:		type = new NnType<18>();  break;
	case ID::N19:		type = new NnType<19>();  break;
	case ID::N20:		type = new NnType<20>();  break;
	case ID::N21:		type = new NnType<21>();  break;
	case ID::N22:		type = new NnType<22>();  break;
	case ID::N23:		type = new NnType<23>();  break;
	case ID::N24:		type = new NnType<24>();  break;
	case ID::N25:		type = new NnType<25>();  break;
	case ID::N26:		type = new NnType<26>();  break;
	case ID::N27:		type = new NnType<27>();  break;
	case ID::N28:		type = new NnType<28>();  break;
	case ID::N29:		type = new NnType<29>();  break;
	case ID::N30:		type = new NnType<30>();  break;
	case ID::N31:		type = new NnType<31>();  break;
	case ID::N32:		type = new NnType<32>();  break;
	case ID::N64:		type = new NnType<64>();  break;
	case ID::N128:	type = new NnType<128>(); break;

	case ID::OBJECT:type = new ObjectType();	break;
	case ID::Q:			type = new RationalType();break;
	case ID::R:			type = new RealType();		break;
	case ID::REGEXP:type = new RegExpType();	break;
	case ID::SEMAPHORE:	type = new SemaphoreType();	break;
	case ID::STRING:type = new StringType(); 	break;
	case ID::TIME:	type = new TimeType();		break;

	case ID::U0: 		type = new UnType<0>();   break;
	case ID::U1: 		type = new UnType<1>();   break;
	case ID::U2: 		type = new UnType<2>();   break;
	case ID::U3: 		type = new UnType<3>();   break;
	case ID::U4: 		type = new UnType<4>();   break;
	case ID::U5: 		type = new UnType<5>();   break;
	case ID::U6: 		type = new UnType<6>();   break;
	case ID::U7: 		type = new UnType<7>();   break;
	case ID::U8: 		type = new UnType<8>();   break;
	case ID::U9:		type = new UnType<9>();   break;
	case ID::U10:		type = new UnType<10>();  break;
	case ID::U11:		type = new UnType<11>();  break;
	case ID::U12:		type = new UnType<12>();  break;
	case ID::U13:		type = new UnType<13>();  break;
	case ID::U14:		type = new UnType<14>();  break;
	case ID::U15:		type = new UnType<15>();  break;
	case ID::U16:		type = new UnType<16>();  break;
	case ID::U17:		type = new UnType<17>();  break;
	case ID::U18:		type = new UnType<18>();  break;
	case ID::U19:		type = new UnType<19>();  break;
	case ID::U20:		type = new UnType<20>();  break;
	case ID::U21:		type = new UnType<21>();  break;
	case ID::U22:		type = new UnType<22>();  break;
	case ID::U23:		type = new UnType<23>();  break;
	case ID::U24:		type = new UnType<24>();  break;
	case ID::U25:		type = new UnType<25>();  break;
	case ID::U26:		type = new UnType<26>();  break;
	case ID::U27:		type = new UnType<27>();  break;
	case ID::U28:		type = new UnType<28>();  break;
	case ID::U29:		type = new UnType<29>();  break;
	case ID::U30:		type = new UnType<30>();  break;
	case ID::U31:		type = new UnType<31>();  break;
	case ID::U32:		type = new UnType<32>();  break;
	case ID::U64:		type = new UnType<64>();  break;
	case ID::U128:	type = new UnType<128>(); break;

	case ID::VOID:	type = new VoidType();		break;

	case ID::Z:			type = new IntegerType();	break;
	case ID::Z0:		type = new ZnType<0>();		break;
	case ID::Z1:		type = new ZnType<1>();		break;
	case ID::Z2:		type = new ZnType<2>();		break;
	case ID::Z3:		type = new ZnType<3>();		break;
	case ID::Z4:		type = new ZnType<4>();		break;
	case ID::Z5:		type = new ZnType<5>();		break;
	case ID::Z6:		type = new ZnType<6>();		break;
	case ID::Z7:		type = new ZnType<7>();		break;
	case ID::Z8:		type = new ZnType<8>();		break;
	case ID::Z9:		type = new ZnType<9>();		break;
	case ID::Z10:		type = new ZnType<10>();	break;
	case ID::Z11:		type = new ZnType<11>();	break;
	case ID::Z12:		type = new ZnType<12>();	break;
	case ID::Z13:		type = new ZnType<13>();	break;
	case ID::Z14:		type = new ZnType<14>();	break;
	case ID::Z15:		type = new ZnType<15>();	break;
	case ID::Z16:		type = new ZnType<16>();	break;
	case ID::Z17:		type = new ZnType<17>();	break;
	case ID::Z18:		type = new ZnType<18>();	break;
	case ID::Z19:		type = new ZnType<19>();	break;
	case ID::Z20:		type = new ZnType<20>();	break;
	case ID::Z21:		type = new ZnType<21>();	break;
	case ID::Z22:		type = new ZnType<22>();	break;
	case ID::Z23:		type = new ZnType<23>();	break;
	case ID::Z24:		type = new ZnType<24>();	break;
	case ID::Z25:		type = new ZnType<25>();	break;
	case ID::Z26:		type = new ZnType<26>();	break;
	case ID::Z27:		type = new ZnType<27>();	break;
	case ID::Z28:		type = new ZnType<28>();	break;
	case ID::Z29:		type = new ZnType<29>();	break;
	case ID::Z30:		type = new ZnType<30>();	break;
	case ID::Z31:		type = new ZnType<31>();	break;
	case ID::Z32:		type = new ZnType<32>();	break;
	case ID::Z64:		type = new ZnType<64>();	break;
	case ID::Z128:	type = new ZnType<128>();	break;

	case ID::LIST: dumpToken( __FILE__, __LINE__, token ); TODO break;
	case ID::MSET: 	type = new MSetType();		break;
	case ID::PQUEUE: dumpToken( __FILE__, __LINE__, token ); TODO break;
	case ID::QUEUE: dumpToken( __FILE__, __LINE__, token ); TODO break;
	case ID::SET: 	type = new SetType();			break;
	case ID::STACK: dumpToken( __FILE__, __LINE__, token ); TODO break;

	case ID::sTYPE_NAME:
	case ID::TYPE_NAME:
 		dumpToken( __FILE__, __LINE__, token );
		TODO
		break;
	}

	return type;
}

bool Parser::parseType( Token & token, Type ** type, ETC et, bool ctorCall )
{
PENTER
	int declarators = 0;

	bool	hasVoid = false; 
	bool	isUPtr = false;
	bool	isRef = false;
	bool	isSPtr = false;
	bool	isWPtr = false;

	while ( token.isModifier() )
	{
		declarators += static_cast<unsigned>(token.id());
		lex(token);
	}

	if( token.isType() )
	{
		*type = getType( token );
		lex(token);
	}
	else
	{
		Expr * expr;
		if( !parseExpr( &expr, et, STR::NONE, token ))
    {
			dumpToken( __FILE__, __LINE__, token );
      TODO
    }

		// todo:
 	}

	// tempArgs 
	if( token.id() == ID::LT )
	{
		while(true)
		{
			Type * arg;
			lex(token);
			if( token.isTypeDecl() )
			{
      	if( !parseType( token, &arg, ETC::COMMA_GT, false ))
	      {
					dumpToken( __FILE__, __LINE__, token );
 	       TODO
 	     }
				
				(*type)->templArgs().push_back(std::pair<const Type *, Expr *>(arg, nullptr ) );
			}
			else
			{
				Expr * expr;
			
				(*type)->templArgs().push_back(std::pair<const Type *, Expr *>( nullptr, expr ) );
			}

			if( token.id() == ID::GT )
			{
				lex(token);
				break;
			}
		}
	}

	// dims 
	if( token.id() == ID::LBRACKET )
	{
		std::vector<Expr *>	dims;
		while(true)
		{
			// dims
			// 	: dims '[' ']'
			// 	| dims '[ dimList ']'
			// 	| '[' ']'
			// 	| '[ dimList ']'
			// 
			// dimList
			// 	: dimList ',' expr
			// 	| expr

			Expr * expr = nullptr;
			if(!parseExpr( &expr, ETC::COMMA_RBRACKET, STR::NONE, token))
			{
 	  		dumpToken( __FILE__, __LINE__, token );
		   	TODO
			}

			if(expr)
				dims.push_back(expr);
	
			if( token.id() == ID::RBRACKET )
			{
			
				lex(token);
				if( token.id() != ID::LBRACKET )
					break;
			}
			else if( token.id() == ID::COMMA )
			{
				// noop
			}
			else
			{
 	  		dumpToken( __FILE__, __LINE__, token );
		   	TODO
			}
		}

		// create vector type
		*type = new VectorType( *type, dims );
	}

	// pointerMods 
	if( token.id() == ID::QUEST )
	{
		hasVoid = true;
		lex(token);
	}
	else if( token.id() == ID::MUL )
	{
		isUPtr = true;
		lex(token);
	}
	else if( token.id() == ID::POW )
	{
   	dumpToken( __FILE__, __LINE__, token );
   	TODO
		lex(token);
	}
	else if( token.id() == ID::ADD )
	{
   	dumpToken( __FILE__, __LINE__, token );
   	TODO
		lex(token);
	}
	else if( token.id() == ID::BAND )
	{
		isRef = true;
		lex(token);
	}
		
	if( token.id() == ID::BAND )
	{
   	dumpToken( __FILE__, __LINE__, token );
   	TODO
		lex(token);
	}
		
	// ( params )
	if( token.id() == ID::LPAREN && !ctorCall )
	{
   	dumpToken( __FILE__, __LINE__, token );
  	TODO
	}

	switch(token.id())
	{
	default:
		if( token.isId() && ((int)et | (int)ETC::ID ))
			return true;
		else
		{
   		dumpToken( __FILE__, __LINE__, token );
			TODO
		}
		break;
	case ID::COMMA:
   	if( (int) et | (int)ETC::COMMA )
    {
      // todo: add type arg
      return true;
    }
    else
		{
   		dumpToken( __FILE__, __LINE__, token );
      TODO
		}
		break;
	case ID::GT:
    if( (int)et | (int)ETC::GT )
		{
       return true;
		}
    else
		{
   		dumpToken( __FILE__, __LINE__, token );
      TODO
		}
		break;
 	case ID::SCOLON:
  {
    if( (int) et | (int)ETC::SCOLON )
      return true;
    else
		{
   		dumpToken( __FILE__, __LINE__, token );
      TODO
		}
  }
  case ID::LBRACE:
  {
    if( (int) et | (int)ETC::LBRACE )
      return true;
    else
		{
   		dumpToken( __FILE__, __LINE__, token );
      TODO
		}
  }
  case ID::LPAREN:
		if( ((int) et | (int)ETC::RPAREN ) )
     	return true;
		break;
	case ID::SRGHT:
  {
    if((int)et | (int)ETC::GT)
    {
      Token gt(token.line(),token.column(), ID::GT );
      pushLookahead( gt );
      return true;
    }
    else
		{
   		dumpToken( __FILE__, __LINE__, token );
      TODO
		}
  }
  }

	return true;
}

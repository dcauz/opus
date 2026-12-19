#include <cassert>
#include "statement.h"
#include "opus.h"
#include "gencodecontext.h"
#include "program.h"
#include "il.h"
#include "type.h"
#include "void.h"
#include "expr.h"
#include "bool.h"
#include "semchkcontext.h"
#include "log.h"
#include "token.h"


/////////////////////////////////////////////////////////////////

const Type * Empty::semCheck( SemCheckContext & ) const 
{
PENTER
	return voidType;
}

const Type * AtomicBlock::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Atomic);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	if( Block * block = dynamic_cast<Block *>(block_))
	{
		auto i = block->begin();
		auto e = block->end();

		while( i != e )
		{
			if( (*i)->semCheck( scc ) == errorType )
			{
				scc.popBlockOwner();
				return errorType;
			}
			++i;
		}
	}
	else
	{
			if( block_->semCheck( scc ) == errorType )
			{
				scc.popBlockOwner();
				return errorType;
			}
	}

	scc.popBlockOwner();
	return voidType;
}

const Type * Block::semCheck( SemCheckContext & scc ) const 
{
PENTER
	SC_SymTblStk sts( scc, symtbl_  );

	scc.pushBlockOwner(BlockOwner::None);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	auto i = statements_->begin();
	auto e = statements_->end();
	while( i != e )
	{
		if( (*i)->semCheck( scc ) == errorType )
		{
			scc.popBlockOwner();
			return errorType;
		}
		++i;
	}

	scc.popBlockOwner();

	return voidType;
}

const Type * CatchBlock::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( errorType == var_->semCheck( scc ) )
		return errorType;
	
	scc.pushBlockOwner(BlockOwner::Catch);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	if( Block * block = dynamic_cast<Block *>(block_))
	{
		auto i = block->begin();
		auto e = block->end();

		while( i != e )
		{
			Statement * s = *i;

			if( s->semCheck( scc ) == errorType )
			{
				scc.popBlockOwner();
				return errorType;
			}

			++i;
		}
	}
	else
	{
		if( block_->semCheck( scc ) == errorType )
		{
			scc.popBlockOwner();
			return errorType;
		}
	}

	scc.popBlockOwner();

	return voidType;
}

const Type * Try::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Try);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	if( Block * block = dynamic_cast<Block *>(block_))
	{
		auto i = block->begin();
		auto e = block->end();

		while( i != e )
		{
			if( (*i)->semCheck( scc ) == errorType )
			{
				scc.popBlockOwner();
				return errorType;
			}
			++i;
		}
	}
	else
	{
			if( block_->semCheck( scc ) == errorType )
			{
				scc.popBlockOwner();
				return errorType;
			}
	}

	scc.popBlockOwner();

	auto ci = catchBlocks_->begin();
	auto ce = catchBlocks_->end();

	while( ci != ce )
	{
		CatchBlock * cb = *ci;

		if( cb->semCheck( scc ) == errorType )
		{
			return errorType;
		}
		++ci;
	}

	return voidType;
}

const Type * EnumMember::semCheck( SemCheckContext & ) const 
{
PENTER
TODO // semCheck
	return voidType;
}

const Type * ExprStatement::semCheck( SemCheckContext & scc ) const 
{
PENTER
	return expr_->semCheck( scc );
}

const Type * Enum::semCheck( SemCheckContext & ) const 
{
PENTER
	TODO // semCheck
	return errorType;
}

/*
const Type * Type::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Class);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	TODO // semCheck

	scc.popBlockOwner();

	return errorType;
}
*/

const Type * Class::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Interface);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	TODO // semCheck

	scc.popBlockOwner();

	return errorType;
}

// Must be contained directly in class, interface or union definition
//
const Type * Private::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( !scc.inTypeDef() )
	{
		LOG( INV_PRIVATE );
		return errorType;
	}
	return voidType;
}

const Type * OperatorDef::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Operator);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	TODO // semCheck
	scc.popBlockOwner();
	return errorType;
}

FunctionDef::~FunctionDef()
{
}

const Type * FunctionDef::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Routine);
	SC_SymTblStk sts( scc, symtbl_  );

	scc.returnType( returnType() );

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	Block * block = dynamic_cast<Block *>(body_);
	const Type * stype = errorType;
	if( block )
			stype = block->semCheck(scc);
	
	scc.popBlockOwner();
	return stype;
}

const Type * PureFuncDef::semCheck( SemCheckContext & ) const 
{
PENTER
	TODO // semCheck
	return errorType;
}

const Type * CtorDef::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Ctor);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	TODO // semCheck
	scc.popBlockOwner();
	return errorType;
}

const Type * VarDef::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( init_ )
	{
		const Type * iType = init_->semCheck( scc );
printf( "%s:%d type %p\n", __FILE__, __LINE__, type_ );		fflush(stdout);
		if( !type_->assignableTo( iType ))
		{
// todo
				return errorType;
		}
printf( "%s:%d this %p start %d\n", __FILE__, __LINE__, this, startLine_ ); fflush(stdout);
	}
	
SNAT
	return voidType;
}

const Type * If::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( cond_->semCheck( scc ) != boolType )
	{
		return errorType;
	}

	Block * block = dynamic_cast<Block *>(if_);
	if(block)
	{
		scc.pushBlockOwner(BlockOwner::If);

		if( !scc.validBlockNesting() )
		{
			scc.popBlockOwner();
			return errorType;
		}

		TODO // semCheck

		scc.popBlockOwner();
	}
	else
	{
		TODO // semCheck
	}

	if(else_)
	{
		block = dynamic_cast<Block *>(else_);
		if(block)
		{
			scc.pushBlockOwner(BlockOwner::Else);

			if( !scc.validBlockNesting() )
			{
				scc.popBlockOwner();
				return errorType;
			}

			TODO // semCheck

			scc.popBlockOwner();
		}
		else
		{
			TODO // semCheck
		}
	}

	return errorType;
}

const Type * For::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::For);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	TODO // semCheck

	scc.popBlockOwner();
	return errorType;
}

const Type * While::semCheck( SemCheckContext & scc ) const 
{
PENTER
	Block * block = dynamic_cast<Block *>(statement_);

	if( block )
	{
		scc.pushBlockOwner(BlockOwner::While);

		if( !scc.validBlockNesting() )
		{
			scc.popBlockOwner();
			return errorType;
		}

		TODO // semCheck

		scc.popBlockOwner();
	}
	else
	{
		TODO // semCheck
	}

	return errorType;
}

const Type * Do::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Until);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner();
		return errorType;
	}

	TODO // semCheck

	scc.popBlockOwner();

	return errorType;
}

const Type * Default::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( !scc.canDefault() )
	{
		LOG( INV_DEFAULT );
		return errorType;
	}
	
	return voidType;
}

const Type * Continue::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( !scc.canContinue())
	{
		LOG( INV_CONTINUE );
		return errorType;
	}
	return voidType;
}

const Type * Break::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( !scc.canBreak())
	{
		LOG( INV_BREAK );
		return errorType;
	}
	return voidType;
}

const Type * Return::semCheck( SemCheckContext & scc ) const 
{
PENTER
	if( value_ != nullptr )
	{
		const Type * retType = value_->semCheck( scc );
		const Type * funcRetType = scc.returnType();
		
		if( dynamic_cast<const VoidType *>(funcRetType) != nullptr )
		{
			TODO
		}

		if(!funcRetType->assignableTo( retType ))
		{
			TODO
		}
		else
			return funcRetType;
	}
	else
	{
		TODO // semCheck
		return errorType;
	}
}

const Type * Case::semCheck( SemCheckContext & ) const 
{
PENTER
	TODO // semCheck
	return errorType;
}

const Type * Switch::semCheck( SemCheckContext & scc ) const 
{
PENTER
	scc.pushBlockOwner(BlockOwner::Switch);

	if( !scc.validBlockNesting() )
	{
		scc.popBlockOwner(); 
		return errorType;
	}

	if( cond_ )
	{
		auto ct = cond_->semCheck( scc );
		if( ct != errorType )
		{
			scc.pushSwitchCondType( ct );
		}
		else
		{
			scc.popBlockOwner();
			return errorType;
		}
	}
	else
	{
		assert( varDef_ );

		auto ct = varDef_->semCheck( scc );
		if( ct != errorType )
		{
			ct = varDef_->type();
			scc.pushSwitchCondType( ct );
		}
		else
		{
			scc.popBlockOwner();
			return errorType;
		}
	}

	auto rc = statement_->semCheck( scc );

	scc.popSwitchCondType();
	scc.popBlockOwner();

	return rc;
}

/////////////////////////////////////////////////////////////////////////////

bool Empty::genCode( GenCodeContext & ) const 
{
	return true;
}

bool AtomicBlock::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Block::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool CatchBlock::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Try::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool ExprStatement::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Enum::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Private::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

/*
bool Type::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}
*/

bool Class::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool VarDef::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool FunctionDef::genCode( GenCodeContext & ) const 
{
/*
	FunctionDefinition * fd = new FunctionDefinition( name() );

	gcc.addFuncAttrs( fd->funcAttrs() );

	Block * body = dynamic_cast<Block *>(body_);
	assert( body );

	BasicBlock * bb = new BasicBlock();

	auto bi = body->begin();
	auto be = body->end();

	while( bi != be )
	{
		Statement * s = *bi;

		TODO // genCode
		++bi;
	}


	gcc.program()->ilEntities().push_back( fd );
*/
	TODO
	return true;
}

bool PureFuncDef::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return true;
}

bool OperatorDef::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool CtorDef::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool If::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool For::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool While::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Do::genCode( GenCodeContext & ) const 
{
	TODO // genCode

	return false;
}

bool Default::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Continue::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Break::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Return::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Case::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Switch::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool EnumMember::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

bool Class::eqCompareTo( const Type*) const
{
	TODO
	return false;
}

bool Class::compareTo( const Type*) const
{
	TODO
	return false;
}

bool Class::assignableTo( const Type*) const
{
	TODO
	return false;
}

bool Type::eqCompareTo( const Type*) const
{
	TODO
	return false;
}

bool Type::compareTo( const Type*) const
{
	TODO
	return false;
}

bool Type::assignableTo( const Type*) const
{
	TODO
	return false;
}

bool Enum::eqCompareTo( const Type*) const
{
	TODO
	return false;
}

bool Enum::compareTo( const Type*) const
{
	TODO
	return false;
}

bool Enum::assignableTo( const Type*) const
{
	TODO
	return false;
}

bool Arg::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * Arg::semCheck( SemCheckContext & ) const
{
PENTER
	TODO
	return nullptr;
}

bool TemplateParam::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * TemplateParam::semCheck( SemCheckContext & ) const
{
PENTER
	TODO
	return nullptr;
}

const char * OperatorDef::opName( ID op )
{
	switch(op)
	{
	default:	return "ERROR";

	case ID::ADD:	return "+";
	case ID::SUB:	return "-";
	case ID::BAND:	return "&";
	case ID::DIV:	return "/";
	case ID::MUL:	return "*";
	case ID::BOR:	return "|";
	case ID::AND:	return "&&";
	case ID::OR:	return "||";
	case ID::BXOR:	return "^";
	case ID::XOR:	return "^^";
	case ID::MOD:	return "%";
	case ID::ASSIGN:return "=";
	case ID::GT:	return ">";
	case ID::LT:	return "<";

	case ID::EQ:	return "==";
	case ID::GE:	return ">=";
	case ID::LE:	return "<=";
	case ID::NE:	return "!=";

	case ID::BAND_ASS:	return "&=";
	case ID::AND_ASS:	return "&&=";
	case ID::DIV_ASS:	return "/=";
	case ID::MUL_ASS:	return "*=";

	case ID::BOR_ASS:	return "|=";
	case ID::OR_ASS:	return "|=";
	case ID::ADD_ASS:	return "+=";
	case ID::SUB_ASS:	return "-=";
	case ID::XOR_ASS:	return "^^=";
	case ID::BXOR_ASS:	return "^=";
	case ID::MOD_ASS:	return "%=";

	case ID::DEC:	return "++";
	case ID::INC:	return "--";
	}
}

#include "opus.h"
#include "expr.h"
#include "integer.h"
#include "mset.h"
#include "semchkcontext.h"
#include "set.h"
#include "symtbl.h"
#include "type.h"
#include "vector.h"


Select::Select( 
	unsigned short						l,
	unsigned short						c,
	int 											dis, 
	Top											* top, 
	std::vector<Column *>		* cols, 
	std::vector<std::string>* tbls, 
	Where										* w, 
	GroupBy 								* gb, 
	Having 									* h ):
  Expr(l,c),
  distinct_(dis), 
  top_(top), 
  cols_(cols), 
  tables_(tbls), 
  where_(w), 
  groupBy_(gb), 
  having_(h)
{
}

bool UnknownRef::genCode( GenCodeContext & ) const
{
  TODO // genCode
  return false;
}

const Type * UnknownRef::semCheck( SemCheckContext & ) const
{
  TODO // semCheck
  return errorType;
}


const Type * Range::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Range::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * ListLit::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool ListLit::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * As::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool As::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Alignas::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Alignas::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Alignof::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Alignof::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Apply::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Apply::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Async::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Async::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Co_await::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Co_await::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Co_yield::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Co_yield::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Eval::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Eval::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Filter::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Filter::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Lambda::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Lambda::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Lazy::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Lazy::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * New::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool New::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Reduce::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Reduce::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Where::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

bool Where::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

////////////////////////////////////////////////////////

const Type * Select::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * FuncCall::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Name::semCheck( SemCheckContext & scc ) const 
{
	SymbolTable * symtbl = scc.currSymTbl;

	Variable * var = symtbl->findVariable( name_ );

  return var->type();
}

const Type * Distinct::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * OrderBy::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Assign::semCheck( SemCheckContext & scc ) const 
{
	const Type	* dst = left_->semCheck( scc );
	const Type	* src = right_->semCheck( scc );

	if( !src->assignableTo( dst ) )
	{
  	TODO // semCheck
	  return errorType;
	}
	return dst;
}

const Type * Add::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * ShiftL::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * ShiftR::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Sub::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Mul::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Exponent::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * MPow::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * PowAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * MPowAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * ParamAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * SpaceShip::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Div::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * MDiv::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * MDivAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * SLftAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * SRghtAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Mod::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * NotEq::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Eq::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * RegExpMatch::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * GreaterEq::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Greater::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * LessEq::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Less::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Dot::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Ptr::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * PtrMem::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * DotMem::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * AddAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * SubAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * MulAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * XPrdAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * DPrdAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * BNotAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * CrossProd::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * DotProd::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * DivAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * ModAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * AndAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * BAndAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * OrAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * BOrAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * XorAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * BXorAssign::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * In::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Or::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Lor::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Xor::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * BXor::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * And::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Land::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Index::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Factorial::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Inc::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Dec::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * PostInc::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * PostDec::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Lnot::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Throw::semCheck( SemCheckContext & scc ) const 
{
  return operand_->semCheck( scc );
}

const Type * Not::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Deref::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Minus::semCheck( SemCheckContext & scc ) const 
{
	const Type * oType = operand_->semCheck(scc);

  if( oType->isNumeric())
		return oType;
	else
		return errorType;
}

const Type * Plus::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Conditional::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Join::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * LeftJoin::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * RightJoin::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * OuterJoin::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * IsVoid::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * CtorCall::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Delete::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

const Type * Sizeof::semCheck( SemCheckContext & ) const 
{
  TODO // semCheck
  return errorType;
}

////////////////////////////////////////////////////////////////////////////

bool Select::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool FuncCall::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Name::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Distinct::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool OrderBy::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Assign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Add::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool ShiftL::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool ShiftR::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Sub::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Mul::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Exponent::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool MPow::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool PowAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool MPowAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool ParamAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool SpaceShip::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Div::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool MDiv::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Mod::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool NotEq::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Eq::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool RegExpMatch::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool GreaterEq::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Greater::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool LessEq::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Less::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Dot::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Ptr::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool PtrMem::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool DotMem::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool AddAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool SubAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool MulAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool XPrdAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool DPrdAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool BNotAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool CrossProd::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool DotProd::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool DivAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool MDivAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool SLftAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool SRghtAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool ModAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool AndAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool BAndAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool OrAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool BOrAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool XorAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool BXorAssign::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool In::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Or::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Lor::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Xor::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool BXor::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool And::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Land::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Index::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Factorial::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Inc::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Dec::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool PostInc::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool PostDec::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Lnot::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Throw::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Not::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Deref::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Minus::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Plus::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Conditional::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Join::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool LeftJoin::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool RightJoin::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool OuterJoin::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool IsVoid::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool CtorCall::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Delete::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

bool Sizeof::genCode( GenCodeContext & ) const 
{
  TODO // genCode
  return false;
}

///////////////////////////////////////////////////////////////////////

bool Literal<Integer *>::genCode( GenCodeContext & gcc ) const
{
  return value_->genCode( gcc );
}

const Type * Literal<Integer *>::semCheck( SemCheckContext & scc ) const
{
  return value_->semCheck( scc );
}

///////////////////////////////////////////////////////////////////////

bool Literal<Vector *>::genCode( GenCodeContext & gcc ) const
{
  return value_->genCode( gcc );
}

const Type * Literal<Vector *>::semCheck( SemCheckContext & scc ) const
{
  return value_->semCheck( scc );
}

///////////////////////////////////////////////////////////////////////

bool Literal<MSet *>::genCode( GenCodeContext & gcc ) const
{
  return value_->genCode( gcc );
}

const Type * Literal<MSet *>::semCheck( SemCheckContext & scc ) const
{
  return value_->semCheck( scc );
}
///////////////////////////////////////////////////////////////////////

bool KeyValue::genCode( GenCodeContext & ) const
{
  TODO // genCode
  return false;
}

const Type * KeyValue::semCheck( SemCheckContext & scc ) const
{
	const Type * keyType = left_->semCheck( scc );
	const Type * valueType = right_->semCheck( scc );

  return new KeyValueType( keyType, valueType );
}

///////////////////////////////////////////////////////////////////////////////

bool BNot::genCode( GenCodeContext & ) const
{
    TODO // genCode
    return false;
}

const Type * BNot::semCheck( SemCheckContext & ) const
{
    TODO // semCheck
    return errorType;
}

///////////////////////////////////////////////////////////////////////////////

bool Abs::genCode( GenCodeContext & ) const
{
    TODO // genCode
    return false;
}

const Type * Abs::semCheck( SemCheckContext & ) const
{
    TODO // semCheck
    return errorType;
}

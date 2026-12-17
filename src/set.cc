#include "set.h"
#include "mset.h"
#include "expr.h"


Set::Set( std::vector<Value *> * v ):values_(v)
{
}

bool Set::genCode( GenCodeContext & ) const
{
TODO // genCode
	return false;
}

const Type * Set::semCheck( SemCheckContext & ) const
{
TODO // semCheck
	return nullptr;
}

bool SetType::eqCompareTo( const Type * t ) const
{
	const SetType * st = dynamic_cast<const SetType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->eqCompareTo( ele );
}

bool SetType::compareTo( const Type * t )  const
{
PENTER
	const SetType * st = dynamic_cast<const SetType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->compareTo( ele );
}

bool SetType::assignableTo( const Type * t ) const
{
PENTER
	const SetType * st = dynamic_cast<const SetType *>(t);
	const Type * ele;
	
	if( st != nullptr )
	{
SNAT
		ele = st->ele();
	}
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
	{
SNAT
		ele = mt->ele();
	}
	else
	{
SNAT
		return false;
	}

SNAT
	return ele_->assignableTo( ele );
}

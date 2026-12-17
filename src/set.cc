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
		ele = st->templArgs()[0].first;
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->templArgs()[0].first;
	else
		return false;

	return templArgs()[0].first->eqCompareTo( ele );
}

bool SetType::compareTo( const Type * t )  const
{
PENTER
	const SetType * st = dynamic_cast<const SetType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->templArgs()[0].first;
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->templArgs()[0].first;
	else
		return false;

	return templArgs()[0].first->compareTo( ele );
}

bool SetType::assignableTo( const Type * t ) const
{
PENTER
	const SetType * st = dynamic_cast<const SetType *>(t);
	const Type * ele;
	
	if( st != nullptr )
	{
SNAT
		ele = st->templArgs()[0].first;
	}
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
	{
SNAT
		ele = mt->templArgs()[0].first;
	}
	else
	{
SNAT
		return false;
	}

SNAT
	return templArgs()[0].first->assignableTo( ele );
}

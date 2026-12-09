#include "multiset.h"
#include "set.h"


Multiset::Multiset( std::vector<Value *> * v ):values_(v)
{
}

bool Multiset::genCode( GenCodeContext & ) const
{
TODO // genCode
	return false;
}

const Type * Multiset::semCheck( SemCheckContext & ) const
{
TODO // semCheck
	return errorType;
}

bool MultisetType::eqCompareTo( const Type * t ) const
{
	const SetType * st = dynamic_cast<const SetType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->eqCompareTo( ele );
}

bool MultisetType::compareTo( const Type * t )  const
{
	const SetType * st = dynamic_cast<const SetType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->compareTo( ele );
}

bool MultisetType::assignableTo( const Type * t ) const
{
	const SetType * st = dynamic_cast<const SetType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->assignableTo( ele );
}

#include "mmap.h"
#include "multiset.h"


MultiMap::MultiMap( std::vector<Value *> * v ):values_(v)
{
}

bool MultiMap::genCode( GenCodeContext & ) const
{
TODO // genCode
	return false;
}

const Type * MultiMap::semCheck( SemCheckContext & ) const
{
TODO // semCheck
	return nullptr;
}

bool MultiMapType::eqCompareTo( const Type * t ) const
{
	const MultiMapType * st = dynamic_cast<const MultiMapType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->eqCompareTo( ele );
}

bool MultiMapType::compareTo( const Type * t )  const
{
	const MultiMapType * st = dynamic_cast<const MultiMapType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->compareTo( ele );
}

bool MultiMapType::assignableTo( const Type * t ) const
{
	const MultiMapType * st = dynamic_cast<const MultiMapType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->assignableTo( ele );
}

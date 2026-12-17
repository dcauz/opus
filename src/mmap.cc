#include "mmap.h"
#include "mset.h"


MMap::MMap( std::vector<Value *> * v ):values_(v)
{
}

bool MMap::genCode( GenCodeContext & ) const
{
TODO // genCode
	return false;
}

const Type * MMap::semCheck( SemCheckContext & ) const
{
TODO // semCheck
	return nullptr;
}

bool MMapType::eqCompareTo( const Type * t ) const
{
	const MMapType * st = dynamic_cast<const MMapType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->eqCompareTo( ele );
}

bool MMapType::compareTo( const Type * t )  const
{
	const MMapType * st = dynamic_cast<const MMapType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->compareTo( ele );
}

bool MMapType::assignableTo( const Type * t ) const
{
PENTER
	const MMapType * st = dynamic_cast<const MMapType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->assignableTo( ele );
}

#include "map.h"
#include "multiset.h"


Map::Map( std::vector<Value *> * v ):values_(v)
{
}

bool Map::genCode( GenCodeContext & ) const
{
TODO // genCode
	return false;
}

const Type * Map::semCheck( SemCheckContext & ) const
{
TODO // semCheck
	return nullptr;
}

bool MapType::eqCompareTo( const Type * t ) const
{
	const MapType * st = dynamic_cast<const MapType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->eqCompareTo( ele );
}

bool MapType::compareTo( const Type * t )  const
{
	const MapType * st = dynamic_cast<const MapType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->compareTo( ele );
}

bool MapType::assignableTo( const Type * t ) const
{
	const MapType * st = dynamic_cast<const MapType *>(t);
	Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MultisetType * mt = dynamic_cast<const MultisetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->assignableTo( ele );
}

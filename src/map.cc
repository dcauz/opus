#include "map.h"
#include "mset.h"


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
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->eqCompareTo( ele );
}

bool MapType::compareTo( const Type * t )  const
{
	const MapType * st = dynamic_cast<const MapType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->compareTo( ele );
}

bool MapType::assignableTo( const Type * t ) const
{
PENTER
	const MapType * st = dynamic_cast<const MapType *>(t);
	const Type * ele;
	
	if( st != nullptr )
		ele = st->ele();
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
		ele = mt->ele();
	else
		return false;

	return ele_->assignableTo( ele );
}

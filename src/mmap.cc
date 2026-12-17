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
	const Type * key;
	const Type * val;
	
	if( const MMapType * st = dynamic_cast<const MMapType *>(t) )
	{
		key = st->templArgs()[0].first;
		const KeyValueType * kvt = dynamic_cast<const KeyValueType *>(key);

		if( kvt == nullptr )
			val = st->templArgs()[1].first;
		else
		{
			val = kvt->valueType();
			key = kvt->keyType();
		}
	}
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
	{
		key = mt->templArgs()[0].first;
		const KeyValueType * kvt = dynamic_cast<const KeyValueType *>(key);

		if( kvt == nullptr )
			val = mt->templArgs()[1].first;
		else
		{
			val = kvt->valueType();
			key = kvt->keyType();
		}
	}
	else
		return false;

	return	templArgs()[0].first->eqCompareTo( key ) &&
					templArgs()[1].first->eqCompareTo( val );
}

bool MMapType::compareTo( const Type * t )  const
{
	const Type * key;
	const Type * val;
	
	if( const MMapType * st = dynamic_cast<const MMapType *>(t) )
	{
		key = st->templArgs()[0].first;
		const KeyValueType * kvt = dynamic_cast<const KeyValueType *>(key);

		if( kvt == nullptr )
			val = st->templArgs()[1].first;
		else
		{
			val = kvt->valueType();
			key = kvt->keyType();
		}
	}
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
	{
		key = mt->templArgs()[0].first;
		const KeyValueType * kvt = dynamic_cast<const KeyValueType *>(key);

		if( kvt == nullptr )
			val = mt->templArgs()[1].first;
		else
		{
			val = kvt->valueType();
			key = kvt->keyType();
		}
	}
	else
		return false;

	return	templArgs()[0].first->compareTo( key ) &&
					templArgs()[1].first->compareTo( val );
}

bool MMapType::assignableTo( const Type * t ) const
{
PENTER
	const Type * key;
	const Type * val;
	
	if( const MMapType * st = dynamic_cast<const MMapType *>(t) )
	{
		key = st->templArgs()[0].first;
		const KeyValueType * kvt = dynamic_cast<const KeyValueType *>(key);

		if( kvt == nullptr )
			val = st->templArgs()[1].first;
		else
		{
			val = kvt->valueType();
			key = kvt->keyType();
		}
	}
	else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
	{
		key = mt->templArgs()[0].first;
		const KeyValueType * kvt = dynamic_cast<const KeyValueType *>(key);

		if( kvt == nullptr )
			val = mt->templArgs()[1].first;
		else
		{
			val = kvt->valueType();
			key = kvt->keyType();
		}
	}
	else
		return false;

	return	templArgs()[0].first->assignableTo( key ) &&
					templArgs()[1].first->assignableTo( val );
}


#include "opus.h"
#include "string.h"
#include <cstring>

StringType	* stringType { new StringType() };
LStringType	* lstringType { new LStringType() };
LTStringType* ltstringType { new LTStringType() };


///////////////////////////////////

bool String::genCode( GenCodeContext & ) const
{
 TODO // genCode
	return false;
}

const Type * String::semCheck( SemCheckContext & ) const
{
	return stringType;
}

///////////////////////////////////

bool LTStringType::eqCompareTo( const Type * t ) const
{
	return dynamic_cast<const StringType *>(t) != nullptr;
}

bool LTStringType::compareTo( const Type * t )  const
{
	return dynamic_cast<const StringType *>(t) != nullptr;
}

bool LTStringType::assignableTo( const Type * t ) const
{
	return t->isString();
}

///////////////////////////////////

bool LStringType::eqCompareTo( const Type * t ) const
{
	return dynamic_cast<const StringType *>(t) != nullptr;
}

bool LStringType::compareTo( const Type * t )  const
{
	return dynamic_cast<const StringType *>(t) != nullptr;
}

bool LStringType::assignableTo( const Type * t ) const
{
	return t->isString();
}

///////////////////////////////////

bool StringType::eqCompareTo( const Type * t ) const
{
	return dynamic_cast<const StringType *>(t) != nullptr;
}

bool StringType::compareTo( const Type * t )  const
{
	return dynamic_cast<const StringType *>(t) != nullptr;
}

bool StringType::assignableTo( const Type * t ) const
{
	return t->isString();
}

///////////////////////////////////

LString::LString( const char * cp ):len_(strlen(cp))
{
	value_ = new char[len_];
	strncpy( value_, cp, len_ );
}

bool LString::genCode( GenCodeContext & ) const
{
 TODO // genCode
	return false;
}

const Type * LString::semCheck( SemCheckContext & ) const
{
	return lstringType;
}

///////////////////////////////////

LTString::LTString( const char * cp ):len_(strlen(cp)), value_(cp)
{
}

bool LTString::genCode( GenCodeContext & ) const
{
 TODO // genCode
	return false;
}

const Type * LTString::semCheck( SemCheckContext & ) const
{
	return ltstringType;
}

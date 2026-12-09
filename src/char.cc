#include "char.h"

CharType	charType;

///////////////////////////////////

bool Char::genCode( GenCodeContext & ) const
{
 TODO // genCode
    return false;
}

const Type * Char::semCheck( SemCheckContext & ) const
{
 TODO // semCheck
    return errorType;
}

bool CharType::eqCompareTo( const Type * t ) const
{
    return dynamic_cast<const CharType *>(t) != nullptr;
}

bool CharType::compareTo( const Type * t )  const
{
    return dynamic_cast<const CharType *>(t) != nullptr;
}

bool CharType::assignableTo( const Type * t ) const
{
    return dynamic_cast<const CharType *>(t) != nullptr;
}


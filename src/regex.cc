#include "regex.h"


sp<RegExpType>	regexType(new RegExpType);

bool RegExpType::eqCompareTo( const Type * t ) const
{
	const RegExpType * re = dynamic_cast<const RegExpType *>(t);

	return nullptr != re;
}

bool RegExpType::compareTo( const Type * t )  const
{
	const RegExpType * re = dynamic_cast<const RegExpType *>(t);

	return nullptr != re;
}

bool RegExpType::assignableTo( const Type * t ) const
{
	const RegExpType * re = dynamic_cast<const RegExpType *>(t);

	return nullptr != re;
}

///////////////////////////////////////////////////////////////////////////////


bool RegExp::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * RegExp::semCheck( SemCheckContext & ) const
{
	TODO
	 return errorType;
}

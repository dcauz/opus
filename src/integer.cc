
#include "opus.h"
#include "complex.h"
#include "float.h"
#include "integer.h"
#include "rational.h"
#include "real.h"


IntegerType	* integerType { new IntegerType() };
NaturalType	* naturalType { new NaturalType() };

InType<32>	*	i32Type		{ new InType<32>() };
InType<64>	*	i64Type		{ new InType<64>() };
InType<128>	*	i128Type	{ new InType<128>() };

NnType<32>	*	n32Type		{ new NnType<32>() };
NnType<64>	*	n64Type		{ new NnType<64>() };
NnType<128>	*	n128Type	{ new NnType<128>() };

UnType<32>	*	u32Type		{ new UnType<32>() };
UnType<64>	*	u64Type		{ new UnType<64>() };
UnType<128>	*	u128Type	{ new UnType<128>() };

ZnType<32>	*	z32Type		{ new ZnType<32>() };
ZnType<64>	*	z64Type		{ new ZnType<64>() };
ZnType<128>	*	z128Type	{ new ZnType<128>() };


////////////////////////////////////////////

// The value is stored in a int64_t and 0 or more uint64_t values. 
//
// Each uint64_t value will hold whose value is between 
// 0 to 9,999,999,999,999,999,999
//
// The int64_t value is unconstrained.
//
Integer::Integer():isNeg_(false)
{
}

Integer::Integer(int i):isNeg_(false)
{
	values_.resize(1);
	values_[0] = i;
}

Integer::Integer(int64_t l):isNeg_(false)
{
	isNeg_ = false;
	values_.resize(1);
	values_[0] = l;
}

Integer::Integer(const char * s, const char * e) :isNeg_(false)
{
	const char  * cp = e;

	size_t len = e-s;
	size_t chunks = (len+9)/10;

	values_.resize(chunks);
	int c = 0;

    // Extract chunks of digits. Each chunck is between 0 and 999,999,999
    while( (cp-10) > s )
    {
        const char * chunk = cp-10;
		uint64_t value = 0;

		while( chunk < cp )
		{
			value = 10*value + *cp-'0';
			++chunk;
		}
		values_[c++] = value;

        cp -= 10;
    }

    if( cp > s )
	{
		uint64_t value = 0;

		while( s < cp )
		{
			value = 10*value + *cp-'0';
			++s;
		}
		values_[c] = value;
	}
}

Integer::~Integer()
{
}

bool Integer::genCode( GenCodeContext & ) const
{
	TODO // genCode
	return false;
}

const Type * Integer::semCheck( SemCheckContext & ) const
{
	return integerType;
}

///////////////////////////////////////////////////////////////////

bool Int8::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Int8::semCheck( SemCheckContext & ) const 
{
	return new InType<8>();
}

///////////////////////////////////////////////////////////////////

bool Int16::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Int16::semCheck( SemCheckContext & ) const 
{
	return new InType<16>();
}

///////////////////////////////////////////////////////////////////

bool Int32::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Int32::semCheck( SemCheckContext & ) const 
{
	return new IntegerType();
}

///////////////////////////////////////////////////////////////////

bool Int64::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Int64::semCheck( SemCheckContext & ) const 
{
// todo: how will it get deleted?
	return new InType<64>();
}

///////////////////////////////////////////////////////////////////

bool Int128::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Int128::semCheck( SemCheckContext & ) const 
{
// todo: how will it get deleted?
	return new InType<128>();
}

///////////////////////////////////////////////////////////////////

bool Uint8::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Uint8::semCheck( SemCheckContext & ) const 
{
	return new UnType<8>();
}

///////////////////////////////////////////////////////////////////

bool Uint16::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Uint16::semCheck( SemCheckContext & ) const 
{
	return new UnType<16>();
}

///////////////////////////////////////////////////////////////////

bool Uint32::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Uint32::semCheck( SemCheckContext & ) const 
{
	return new UnType<32>();
}

///////////////////////////////////////////////////////////////////

bool Uint64::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Uint64::semCheck( SemCheckContext & ) const 
{
	return new UnType<64>();
}

///////////////////////////////////////////////////////////////////

bool Uint128::genCode( GenCodeContext & ) const 
{
	TODO // genCode
	return false;
}

const Type * Uint128::semCheck( SemCheckContext & ) const 
{
	return new UnType<128>();
}

///////////////////////////////////////////////////////////////////

bool IntegerType::eqCompareTo( const Type * t ) const
{
	return t->isNumeric();
}

bool IntegerType::compareTo( const Type * t )  const
{
	return t->isNumeric();
}

bool IntegerType::assignableTo( const Type * t ) const
{
	return t->isNumeric();
}

///////////////////////////////////////////////////////////////////

bool NaturalType::eqCompareTo( const Type * t ) const
{
	return t->isNumeric();
}

bool NaturalType::compareTo( const Type * t )  const
{
	return t->isNumeric();
}

bool NaturalType::assignableTo( const Type * t ) const
{
	return t->isNumeric();
}

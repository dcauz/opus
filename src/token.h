#pragma once

#include "date.h"
#include "datetime.h"
#include "time.h"
#include "duration.h"
#include "integer.h"
#include "real.h"

#include <string>
#include <cstring>


enum class ID : unsigned int
{
	NIL  = 0,

	///////////////////////////////////////
	// Operators and punctuators
	///////////////////////////////////////
	ADD_ASS,		// +=
	BAND_ASS,		// &=
	CRS_PROD,		// [*]
	DEC,				// --
	DIV_ASS,		// /=
	DOT_ASK,		// .*
	DOT_DOT,		// ..
	DOT_DOT_DOT,// ...
	DOT_PROD,		// [.]

	// 10
	AND,				// &&
	EQ, 				// ==
	POW,		 		// **
	POW_ASS,	 	// **=
	FACTORIAL,  // .!
	GE,			 		// >=
	INC,		 		// ++
	LE,			 		// <=
	M_DIV,		 	// [/]
	MOD_ASS,	 	// %=

	// 20
	MUL_ASS,	 	// *=
	M_POW,		 	// [**]
	MPTR,		 		// ->*
	NE,			 		// !=
	OR,			 		// ||
	BOR_ASS,	 	// |=
	PARAM_ASS,	// :=
	POST_DEC,	 	// .--
	POST_INC,	 	// .++
	PTR,		 		// ->

	// 30
	SS,			 		// <=>
	DEREF,			// * .
	SLFT,				// <<
	NOT   =33,	// !
	SRGHT,		 	// >>
	SRGHT_ASS,	// >>=
	MOD   =37,	// %
	BAND  =38,	// &

	// 40
	LPAREN=40,	// (
	RPAREN=41,	// )
	MUL   =42,	// *
	ADD   =43,	// +
	COMMA =44,	// ,
	SUB   =45,	// -
	DOT   =46,	// .
	DIV   =47,	// /
	SLFT_ASS,		// <<=
	SUB_ASS,	 	// -=

	// 50
	BNOT_ASS,	 	// ~=
	UNIARY_MINUS,// -.
	UNIARY_PLUS,// +.
	XOR_ASS,	 	// ^^=
	IN,         // <-
	OR_ASS,	    // ||=
	AND_ASS,    // &&=
	INSERT,     // insert
	COLON =58,  // :
	SCOLON=59,	// ;

	// 60
	LT    =60,	// <
	ASSIGN=61,	// =
	GT    =62,	// >
	QUEST =63,	// ?
	SELECT,     // select
	UPDATE,     // update
	S_DELETE,   // delete (SQL)
	ABS,        // |.
	XOR,				// ^
	BXOR_ASS,	 	// ^=

	// 70
	BNOT  =70,	// ~

	LBRACKET=91,// [
	BSLASH=92,	// back slash
	RBRACKET=93,// ]
	BXOR  =94,	// ^^

	LBRACE=123,	// {
	BOR   =124,	// |
	RBRACE=125,	// }
  RE_MATCH=126,// ~

	///////////////////////////////////////
	// Built in type names
	// ////////////////////////////////////
	BUILT_IN_TYPES_FIRST,

	AUTO,
	BOOL,
	C, 
	CHAR,
	DATE, 
	DATETIME, 
	DLIST, 
	DQUEUE, 
	DURATION,
	F32, F64, F80, 
	GRAPH,         
	HEAP,
	I0, I1, I2, I3, I4, I5, I6, I7, I8, I9, 
	I10, I11, I12, I13, I14, I15, I16, I17, I18, I19, 
	I20, I21, I22, I23, I24, I25, I26, I27, I28, I29, 
	I30, I31, I32, 
	I64 = I0 + 64, I128 = I0 + 128,

	LIST,
	LSTRING,
	LTSTRING,
	MAP, MMAP,
	MSET,
	MUTEX,
	N,
	N0, N1, N2, N3, N4, N5, N6, N7, N8, N9, 
	N10, N11, N12, N13, N14, N15, N16, N17, N18, N19, 
	N20, N21, N22, N23, N24, N25, N26, N27, N28, N29, 
	N30, N31, N32, 
	N64 = N0 + 64, N128 = N0 + 128,
	OBJECT,
	PQUEUE,
	Q,
	QUEUE,
	R,
	REGEXP,
	SEMAPHORE,
	STACK,
	STRING,
	SET,
	TIME,

	U0, U1, U2, U3, U4, U5, U6, U7, U8, U9, 
	U10, U11, U12, U13, U14, U15, U16, U17, U18, U19, 
	U20, U21, U22, U23, U24, U25, U26, U27, U28, U29, 
	U30, U31, U32, 
	U64 = U0 + 64, U128 = U0 + 128,

	VOID,

	Z,
	Z0, Z1, Z2, Z3, Z4, Z5, Z6, Z7, Z8, Z9, 
	Z10, Z11, Z12, Z13, Z14, Z15, Z16, Z17, Z18, Z19, 
	Z20, Z21, Z22, Z23, Z24, Z25, Z26, Z27, Z28, Z29, 
	Z30, Z31, Z32, 
	Z64 = Z0 + 64, Z128 = Z0 + 128,

	BUILT_IN_TYPES_LAST,

	///////////////////////////////////////
	// Function signature keywords
	///////////////////////////////////////

	FINAL_FUNC, // final
	IMPLICIT,	// implicit
	OVERRIDE,	// override
	NOEXCEPT,	// noexcept

	///////////////////////////////////////
	// names
	///////////////////////////////////////

	FIRST_DEFINED_TYPE_NAME,

	CLASS_NAME,
	ENUM_NAME,
	INTERFACE_NAME, 
	MODULE_NAME,
	RELATION_NAME,
	UNION_NAME,

	LAST_DEFINED_TYPE_NAME,

	FUN_NAME,
	sFUN_NAME,

	FUNCTION_NAME,
	sFUNCTION_NAME,

	VARIABLE_NAME,
	sVARIABLE_NAME,

	TYPE_NAME,	// using typeName = ...
	sTYPE_NAME,

	ID,
	sID,

	UNKNOWN_NAME,

	///////////////////////////////////////
	// LITERALS and constants
	///////////////////////////////////////
	_E, 		// .e
	FALSE, 		
	_GAMMA,		// .gamma
	_I,			// .i
	_INF,		// .inf
	_NAN,		// .nan
	_PHI,		// .phi
	_PI,		// .pi
	TRUE,		
	THIS,

	CHAR_LIT,			// 'x'
	sCHAR_LIT,		// 'x'

	DATETIME_LIT,	// d"YYYY-MM-DD:HH:MM:SS[:sssssssss]"
	TIME_LIT,     // t"HH:MM:SS:sssssssss"
	DATE_LIT,			// d"YYYY-MM-DD"
	YEARS_LIT,    // 111Y
	MONTHS_LIT,		// 10M
	DAYS_LIT,     // 111D
	HOURS_LIT,    // 111h
	MINS_LIT,     // 111m
	SECS_LIT,     // 111.123s

	F32_LIT,
	F64_LIT,
	F80_LIT,

	I32_LIT,      // 1111i32 or i
	I64_LIT,      // 1111i64
	I128_LIT,     // 1111i128

	U32_LIT,      // 111u32 or u		or 01234567				octal
	U64_LIT,      // 111u64
	U128_LIT,     // 1111u128

	N_LIT,        // 1212N

	LSTRING_LIT,  // l"sss"
	sLSTRING_LIT, // l"sss"

	LTSTRING_LIT, // L"aaa"
	sLTSTRING_LIT,// L"aaa"

	STRING_LIT,   // "ssss"
	sSTRING_LIT,  // "ssss"

	REGEXP_LIT,   // r"s*"
	sREGEXP_LIT,  // r"s*"

	SEQ_LIT,			// [ e1, e2, ... ]
	MSET_LIT,			// { e1, e2, ... }
	MMAP_LIT,			// { k1:v1, k2:v2, ... }

	///////////////////////////////////////
	// Type constructors
	///////////////////////////////////////
	CLASS,
	ENUM,
	FUN,
	INTERFACE, 
	RELATION,
	UNION,

	///////////////////////////////////////
	// Type constructor keywords
	///////////////////////////////////////
	EXTEND,
	IMPLEMENT,

	///////////////////////////////////////
	// Flow control
	///////////////////////////////////////
	ASSERT,
	BREAK,
	CASE, 
	CATCH, 
	CO_AWAIT,
	CONTINUE,
	CO_RETURN,
	CO_YIELD,
	DEFAULT, 
	DO, 
	ELSE, 
	FOR, 
	IF, 
	IMPORT,
	RETURN,
	SWITCH,
	THROW,
	TRY,
	WHILE,

	ASYNC,

	///////////////////////////////////////
	// Expression generators
	///////////////////////////////////////

	ALIGNAS,
	ALIGNOF,
	DELETE,
	EVAL,
	IS_VOID,
	NEW,
	SIZEOF,
	TYPEID,

	TYPE,

	VA_ARGS,

	L_COMMENT,
	sL_COMMENT,
	ML_COMMENT,
	sML_COMMENT,

	// error tokens
	sINVALID_NUMBER,
	INVALID_NUMBER,

	sINVALID_STRING,
	INVALID_STRING,

	ERROR,

	///////////////////////////////////////
	// Type modifiers
	///////////////////////////////////////

	FIRST_TYPE_MODIFIER,

	ATOMIC       = 1 << 9,
	FINAL        = 1 << 10,
	INLINE       = 1 << 11,
	MUTABLE      = 1 << 12,
	PRIVATE      = 1 << 13,
	PUBLIC       = 1 << 14,
	PURE         = 1 << 15,
	THREAD_LOCAL = 1 << 16,

	LAST_TYPE_MODIFIER,
};

struct Token
{
	Token() :id_(ID::NIL) {}
	Token( unsigned short l, unsigned short c, ID id ):
		line_(l),
		column_(c),
		id_(id)
	{}

	Token(const Token & );

	Token( Token && );
	Token & operator = ( Token && );

	~Token();

	unsigned short line() const   { return line_; }
	unsigned short column() const { return column_; }

	void set( unsigned short l, unsigned short c, ID i )
	{
		line_   = l;
		column_ = c;
		id_     = i;
	}
	void set( unsigned short l, unsigned short c, int32_t i )
	{
		line_   = l;
		column_ = c;
		id_     = ID::I32_LIT;
		i32_	= i;
	}
	void set( unsigned short l, unsigned short c, uint32_t u )
	{
		line_   = l;
		column_ = c;
		id_     = ID::U32_LIT;
		u32_	= u;
	}
	void set( unsigned short l, unsigned short c, int64_t i )
	{
		line_   = l;
		column_ = c;
		id_     = ID::I64_LIT;
		i64_	= i;
	}
	void set( unsigned short l, unsigned short c, uint64_t u )
	{
		line_   = l;
		column_ = c;
		id_     = ID::U64_LIT;
		u64_	= u;
	}
	void set( unsigned short l, unsigned short c, __int128_t i )
	{
		line_   = l;
		column_ = c;
		id_     = ID::I128_LIT;
		i128_	= i;
	}
	void set( unsigned short l, unsigned short c, __uint128_t u )
	{
		line_   = l;
		column_ = c;
		id_     = ID::U128_LIT;
		u128_	= u;
	}
	void set( unsigned short l, unsigned short c, float f )
	{
		line_   = l;
		column_ = c;
		id_     = ID::F32_LIT;
		f32_	= f;
	}
	void set( unsigned short l, unsigned short c, double d )
	{
		line_   = l;
		column_ = c;
		id_     = ID::F64_LIT;
		f64_	= d;
	}
	void set( unsigned short l, unsigned short c, __float80 ld )
	{
		line_   = l;
		column_ = c;
		id_     = ID::F80_LIT;
		f80_	= ld;
	}

	void set( unsigned short l, unsigned short c, ID sid, ID id, const std::string & lex)
	{
		line_   = l;
		column_ = c;

		if( lex.size() < 16 )
		{
			strcpy( shortLex_, lex.c_str());
			id_ = sid;
		}
		else
		{
			lexium_= new std::string(lex);
			id_ = id;
		}
	}
	void set( unsigned short l, unsigned short c, const Date & d )
	{
		line_   = l;
		column_ = c;
		id_     = ID::DATE_LIT;
		u32_    = d.toUint32();
	}
	void set( unsigned short l, unsigned short c, const Datetime & dt )
	{
		line_   = l;
		column_ = c;
		id_     = ID::DATETIME_LIT;
		u128_   = dt.toUint128();
	}
	void set( unsigned short l, unsigned short c, const Time & t )
	{
		line_   = l;
		column_ = c;
		id_     = ID::TIME_LIT;
		u64_	= t.toUint64();
	}
	void set( unsigned short l, unsigned short c, const Year & y )
	{
		line_   = l;
		column_ = c;
		id_     = ID::YEARS_LIT;
		i32_	= y.toInt();
	}
	void set( unsigned short l, unsigned short c, const Month & m )
	{
		line_   = l;
		column_ = c;
		id_     = ID::MONTHS_LIT;
		i32_	= m.toInt();
	}
	void set( unsigned short l, unsigned short c, const Day & d )
	{
		line_   = l;
		column_ = c;
		id_     = ID::DAYS_LIT;
		i32_	= d.toInt();
	}
	void set( unsigned short l, unsigned short c, const Hour & h )
	{
		line_   = l;
		column_ = c;
		id_     = ID::HOURS_LIT;
		i32_	= h.toInt();
	}
	void set( unsigned short l, unsigned short c, const Minute & m )
	{
		line_   = l;
		column_ = c;
		id_     = ID::MINS_LIT;
		i32_	= m.toInt();
	}
	void set( unsigned short l, unsigned short c, const Second & s )
	{
		line_   = l;
		column_ = c;
		id_     = ID::SECS_LIT;
		f64_	= s.toDouble();
	}
	void set( unsigned short l, unsigned short c, Integer * i )
	{
		line_   = l;
		column_ = c;
		id_     = ID::N_LIT;
		integer_= i;
	}

	void lexium( char );
	void add( char, int pos );

	bool isBasicType() const	{ return id_ > ID::BUILT_IN_TYPES_FIRST && id_ < ID::BUILT_IN_TYPES_LAST; }
	bool isDefinedType() const{ return id_ > ID::FIRST_DEFINED_TYPE_NAME && id_ < ID::LAST_DEFINED_TYPE_NAME; }
	bool isType() const       { return isBasicType() || isDefinedType(); }
	bool isModifier() const		{ return id_ > ID::FIRST_TYPE_MODIFIER && id_ < ID::LAST_TYPE_MODIFIER; }
	bool isTypeDecl() const		{ return isType() || isModifier(); }
	bool isPointer() const		{ return id_ == ID::MUL || id_ == ID::XOR || id_ == ID::ADD; }

	bool isLongString() const { return 	id_ == ID::FUN_NAME || 
																			id_ == ID::FUNCTION_NAME ||
																			id_ == ID::TYPE_NAME ||
																			id_ == ID::VARIABLE_NAME || 
																			id_ == ID::ID ||
																			id_ == ID::CHAR_LIT || id_ == ID::LSTRING_LIT ||
																			id_ == ID::LTSTRING_LIT || id_ == ID::STRING_LIT ||
																			id_ == ID::L_COMMENT || id_ == ID::ML_COMMENT ||
																			id_ == ID::REGEXP_LIT ||
																			id_ == ID::INVALID_NUMBER || id_ == ID::INVALID_STRING; }

	bool isString() const 		{ return	id_ == ID::LSTRING_LIT || id_ == ID::LTSTRING_LIT ||
																			id_ == ID::sLSTRING_LIT || id_ == ID::sLTSTRING_LIT ||
																			id_ == ID::STRING_LIT || id_ == ID::sSTRING_LIT; }

	ID	id() const						{ return id_; }
	void id( ID newId ) 			{ id_ = newId; }

	bool isId() const					{ return id_ == ID::ID || id_ == ID::sID; }
	bool isVar() const				{ return id_ == ID::VARIABLE_NAME || id_ == ID::sVARIABLE_NAME; }
	bool isComment() const		{ return	id_ == ID::L_COMMENT || id_ == ID::sL_COMMENT ||
																			id_ == ID::ML_COMMENT || id_ == ID::sML_COMMENT; }

	bool is_as() const     		{ return id_ == ID::sID && strncmp( shortLex_, "as", 			2 ) == 0; }
	bool is_asc() const				{ return id_ == ID::sID && strncmp( shortLex_, "asc", 		3 ) == 0; }
	bool is_by() const				{ return id_ == ID::sID && strncmp( shortLex_, "by", 			2 ) == 0; }
	bool is_closure() const		{ return id_ == ID::sID && strncmp( shortLex_, "closure", 7 ) == 0; }
	bool is_column() const		{ return id_ == ID::sID && strncmp( shortLex_, "column", 	6 ) == 0; }
	bool is_distinct() const	{ return id_ == ID::sID && strncmp( shortLex_, "distinct",8 ) == 0; }
	bool is_dsc() const				{ return id_ == ID::sID && strncmp( shortLex_, "dsc", 		3 ) == 0; }
	bool is_extend() const 		{ return id_ == ID::sID && strncmp( shortLex_, "extend", 	6 ) == 0; }
	bool is_fetch() const			{ return id_ == ID::sID && strncmp( shortLex_, "fetch", 	5 ) == 0; }
	bool is_first() const			{ return id_ == ID::sID && strncmp( shortLex_, "first", 	5 ) == 0; }
	bool is_foreign() const		{ return id_ == ID::sID && strncmp( shortLex_, "foreign", 7 ) == 0; }
	bool is_from() const			{ return id_ == ID::sID && strncmp( shortLex_, "from", 		4 ) == 0; }
	bool is_full() const			{ return id_ == ID::sID && strncmp( shortLex_, "full", 		4 ) == 0; }
	bool is_group() const			{ return id_ == ID::sID && strncmp( shortLex_, "group", 	5 ) == 0; }
	bool is_having() const		{ return id_ == ID::sID && strncmp( shortLex_, "having", 	6 ) == 0; }
	bool is_header() const		{ return id_ == ID::sID && strncmp( shortLex_, "header", 	6 ) == 0; }
	bool is_implement() const	{ return id_ == ID::sID && strncmp( shortLex_, "implement",9 ) == 0; }
	bool is_implicit() const	{ return id_ == ID::sID && strncmp( shortLex_, "implicit",8 ) == 0; }
	bool is_index() const			{ return id_ == ID::sID && strncmp( shortLex_, "index", 	5 ) == 0; }
	bool is_inner() const			{ return id_ == ID::sID && strncmp( shortLex_, "inner", 	5 ) == 0; }
	bool is_into() const			{ return id_ == ID::sID && strncmp( shortLex_, "into", 		4 ) == 0; }
	bool is_join() const			{ return id_ == ID::sID && strncmp( shortLex_, "join", 		4 ) == 0; }
	bool is_key() const				{ return id_ == ID::sID && strncmp( shortLex_, "key", 		3 ) == 0; }
	bool is_left() const			{ return id_ == ID::sID && strncmp( shortLex_, "left", 		4 ) == 0; }
	bool is_noexcept() const	{ return id_ == ID::sID && strncmp( shortLex_, "noexcept",8 ) == 0; }
	bool is_offset() const		{ return id_ == ID::sID && strncmp( shortLex_, "offset",	6 ) == 0; }
	bool is_on() const				{ return id_ == ID::sID && strncmp( shortLex_, "on", 			2 ) == 0; }
	bool is_only() const			{ return id_ == ID::sID && strncmp( shortLex_, "only", 		4 ) == 0; }
	bool is_order() const			{ return id_ == ID::sID && strncmp( shortLex_, "order", 	5 ) == 0; }
	bool is_outer() const			{ return id_ == ID::sID && strncmp( shortLex_, "outer", 	5 ) == 0; }
	bool is_override() const	{ return id_ == ID::sID && strncmp( shortLex_, "override",8 ) == 0; }
	bool is_percent() const		{ return id_ == ID::sID && strncmp( shortLex_, "percent", 7 ) == 0; }
	bool is_primary() const		{ return id_ == ID::sID && strncmp( shortLex_, "primary", 7 ) == 0; }
	bool is_right() const			{ return id_ == ID::sID && strncmp( shortLex_, "right", 	5 ) == 0; }
	bool is_row() const				{ return id_ == ID::sID && strncmp( shortLex_, "row", 		3 ) == 0; }
	bool is_rows() const			{ return id_ == ID::sID && strncmp( shortLex_, "rows", 		4 ) == 0; }
	bool is_ties() const			{ return id_ == ID::sID && strncmp( shortLex_, "ties", 		4 ) == 0; }
	bool is_save() const			{ return id_ == ID::sID && strncmp( shortLex_, "save", 		4 ) == 0; }
	bool is_source() const		{ return id_ == ID::sID && strncmp( shortLex_, "source", 	6 ) == 0; }
	bool is_top() const				{ return id_ == ID::sID && strncmp( shortLex_, "top", 		3 ) == 0; }
	bool is_unique() const		{ return id_ == ID::sID && strncmp( shortLex_, "unique", 	6 ) == 0; }
	bool is_values() const		{ return id_ == ID::sID && strncmp( shortLex_, "values", 	6 ) == 0; }
	bool is_where() const			{ return id_ == ID::sID && strncmp( shortLex_, "where", 	5 ) == 0; }
	bool is_with() const			{ return id_ == ID::sID && strncmp( shortLex_, "with", 		4 ) == 0; }

	const char * str() const	{ return isLongString() ? lexium_->c_str() : shortLex_; }

	size_t str_size() const		{ return isLongString() ? lexium_->size() : strlen(shortLex_); }

	int8_t   	i8() const	{ return i8_; }
	uint8_t  	u8() const	{ return u8_; }

	int16_t  	i16() const	{ return i16_; }
	uint16_t 	u16() const	{ return u16_; }

	int32_t 	i32() const	{ return i32_; }
	uint32_t	u32() const	{ return u32_;	}

	int64_t 	i64() const	{ return i64_; }
	uint64_t 	u64() const	{ return u64_;	}

	__int128_t  i128() const{ return i128_; }
	__uint128_t u128() const{ return u128_; }

	float		f32() const	{ return f32_; }
	double		f64() const	{ return f64_; }
	long double	f80() const	{ return f80_; }

	Integer * integer() const { return integer_; }

	void	setFunction()	{ if( id_ == ID::ID ) id_ = ID::FUNCTION_NAME; else id_ = ID::sFUNCTION_NAME; }
	void	setType()			{ if( id_ == ID::ID ) id_ = ID::TYPE_NAME; 		 else id_ = ID::sTYPE_NAME; }
	void	setVariable()	{ if( id_ == ID::ID ) id_ = ID::VARIABLE_NAME; else id_ = ID::sVARIABLE_NAME; }

	void	setNameType( ID n )	{ id_ = n; }

	void	clear() { id_ = ID::NIL; }

private:
	unsigned short line_;
	unsigned short column_;

	ID id_;

	union
	{
		int8_t   	i8_;
		uint8_t  	u8_;
		int16_t  	i16_;
		uint16_t 	u16_;
		int32_t 	i32_;
		uint32_t	u32_;		// or date
		int64_t 	i64_;
		uint64_t 	u64_;		// or time
		__int128_t  i128_;
		__uint128_t u128_; 	// or datetime
		float		f32_;
		double		f64_;
		long double	f80_;

		char		shortLex_[sizeof(__int128_t)];
		std::string*lexium_;
		Integer	   *integer_;
	};
};

struct Keyword
{
	ID id;
	const char * lexium;
};

extern Keyword keyWords[];
extern unsigned noOfKeyWords;

void dumpToken( const char *, int, const Token & tok );

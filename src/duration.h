#pragma once

#include "type.h"
#include "value.h"

#include <cstdint>


class Duration: public Value
{
public:
	Duration( int d, int h, int m, int s, int ms );

	uint64_t	toUint64() const;

private:
	int d_;
	int h_;
	int m_;
	int s_;
	int ms_;
};

class DurationType: public Type
{
public:

	bool eqCompareTo( const Type * ) const override;
	bool compareTo( const Type * ) const override;
	bool assignableTo( const Type * ) const override;

	TID tid() const { return TID::DURATION; }
};

class Year : public Value
{
public:
	Year( int y );

	bool genCode( GenCodeContext & gcc ) const;
	const Type * semCheck( SemCheckContext & scc ) const;

	int toInt() const { return y_; }

private:
	int y_;
};

class Month : public Value
{
public:
	Month( int m );

	bool genCode( GenCodeContext & gcc ) const;
  const Type * semCheck( SemCheckContext & scc ) const;

	int toInt() const { return m_; }

private:
	int m_;
};

class Day : public Value
{
public:
	Day( int d );

	bool genCode( GenCodeContext & gcc ) const;
	const Type * semCheck( SemCheckContext & scc ) const;

	int toInt() const { return d_; }

private:
	int d_;
};

class Hour : public Value
{
public:
	Hour( int h );

	bool genCode( GenCodeContext & gcc ) const;
	const Type * semCheck( SemCheckContext & scc ) const;

	int toInt() const { return h_; }

private:
	int h_;
};

class Minute : public Value
{
public:
	Minute( int m );

	bool genCode( GenCodeContext & gcc ) const;
	const Type * semCheck( SemCheckContext & scc ) const;

	int toInt() const { return m_; }

private:
	int m_;
};

class Second : public Value
{
public:
	Second( double s );

	bool genCode( GenCodeContext & gcc ) const;
	const Type * semCheck( SemCheckContext & scc ) const;

	double toDouble() const { return s_; }

private:
	double s_;
};

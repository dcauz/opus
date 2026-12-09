#pragma once

#include "collection.h"
#include "value.h"


class Expr;


class MatrixType: public CollectionType
{
public:
	MatrixType( Type * ele, int r, int c ):CollectionType(ele), 
		rows_(r), cols_(c) {}

    bool eqCompareTo( const Type * ) const override;
    bool compareTo( const Type * ) const override;
    bool assignableTo( const Type * ) const override;

	int rows() const { return rows_; }
	int cols() const { return cols_; }

private:
	int rows_;
	int cols_;
};

class Matrix: public Value
{
public:

	bool genCode( GenCodeContext & gcc ) const override;
	const Type * semCheck( SemCheckContext & scc ) const override;

private:
	MatrixType * type_;
};


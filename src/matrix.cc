#include "matrix.h"

bool MatrixType::eqCompareTo( const Type * t ) const
{
PENTER
	const MatrixType * mt = dynamic_cast<const MatrixType *>(t);

	if( mt == nullptr )
		return false;

	TODO // comp/assign
	return false;
}

bool MatrixType::compareTo( const Type * t )  const
{
PENTER
	const MatrixType * mt = dynamic_cast<const MatrixType *>(t);

	if( mt == nullptr )
		return false;

	TODO // comp/assign
	return false;
}

bool MatrixType::assignableTo( const Type * t ) const
{
PENTER
	const MatrixType * mt = dynamic_cast<const MatrixType *>(t);

	if( mt == nullptr )
		return false;

	TODO // comp/assign
	return false;
}

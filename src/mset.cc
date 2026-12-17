#include "mset.h"
#include "set.h"
#include "expr.h"


MSet::MSet( std::vector<Expr *> && vals ): values_(vals) {}

MSet::~MSet()
{
	for( Expr * e : values_ )
		delete e;
}

bool MSet::genCode( GenCodeContext & ) const
{
	TODO
	return false;
}

const Type * MSet::semCheck( SemCheckContext & scc ) const
{
  // Compute the type of the elements. If they have disjoint types
  // then a type sum is generated.
  //
  const Type  * eleType;
  for( auto e : values_ )
  {
    const Type  * eType = e->semCheck( scc );
    if( eType == errorType )
    {
TODO
    }
    else
    {
      // todo: handle different types
      eleType = eType;
    }
  }

  MSetType * ans = new MSetType();
	ans->templArgs().push_back( std::pair<const Type *, Expr *>(eleType, nullptr ));

	return ans;
}

///////////////////////////////////////////////////////////////////////////////

bool MSetType::eqCompareTo( const Type * t ) const
{
  const SetType * st = dynamic_cast<const SetType *>(t); 
  const Type * ele;
  
  if( st != nullptr )
    ele = st->templArgs()[0].first;
  else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
    ele = mt->templArgs()[0].first;
  else
    return false;

  return templArgs()[0].first->eqCompareTo( ele );
}

bool MSetType::compareTo( const Type * t )  const
{
  const SetType * st = dynamic_cast<const SetType *>(t);
  const Type * ele;
  
  if( st != nullptr )
    ele = st->templArgs()[0].first;
  else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
    ele = mt->templArgs()[0].first;
  else
    return false;

  return templArgs()[0].first->compareTo( ele );
}

bool MSetType::assignableTo( const Type * t ) const
{
PENTER
  const SetType * st = dynamic_cast<const SetType *>(t);
  const Type * ele;
  
  if( st != nullptr )
    ele = st->templArgs()[0].first;
  else if( const MSetType * mt = dynamic_cast<const MSetType *>(t))
    ele = mt->templArgs()[0].first;
  else
    return false;

  return templArgs()[0].first->assignableTo( ele );
}

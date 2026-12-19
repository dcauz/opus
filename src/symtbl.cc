#include "symtbl.h"
#include "type.h"
#include "statement.h"


using namespace std;


SymbolTable::~SymbolTable()
{
printf( "%s:%d symtbl dtor %p\n", __FILE__, __LINE__, this );
}

bool SymbolTable::addType( Type * t )
{
printf( "%s:%d symtbl %p: add type %s\n", __FILE__, __LINE__, this, t->name().c_str() );
	Symbol * sym = find( t->name(), false );

	if( sym != nullptr )
		return false;

	symbols_.insert( make_pair( t->name(), t ));

	return true;
}

bool SymbolTable::addVariable( Variable * v )
{
printf( "%s:%d symtbl %p: add variable %s\n", __FILE__, __LINE__, this, v->name().c_str() );
	Symbol * sym = find( v->name(), false );

	if( sym != nullptr )
		return false;

	symbols_.insert( make_pair( v->name(), v ));

	return true;
}

bool SymbolTable::addFunction( FunctionType	* ft )
{
printf( "%s:%d symtbl %p: add function %s\n", __FILE__, __LINE__, this, ft->name().c_str() );
	Symbol * sym = find( ft->name(), false );

	if( sym != nullptr )
	{
		// Functions with different signatures can be added to the same symbol table
		//
TODO
	}

	symbols_.insert( make_pair( ft->name(), ft ));

	return true;
}

bool SymbolTable::addModule( Module * ns )
{
printf( "%s:%d symtbl %p: add module %s\n", __FILE__, __LINE__, this, ns->name().c_str() );
	Symbol * sym = find( ns->name(), false );

	if( sym != nullptr )
		return false;

	symbols_.insert( make_pair( ns->name(), ns ));

	return true;
}

bool SymbolTable::addEnumMember( EnumMember * em )
{
printf( "%s:%d symtbl %p: add enum mem %s\n", __FILE__, __LINE__, this, em->name().c_str() );
	Symbol * sym = find( em->name(), false );

	if( sym != nullptr )
		return false;

	symbols_.insert( make_pair( em->name(), em ));

	return true;
}

Symbol * SymbolTable::find( const std::string & n, bool searchParents )
{
	auto it = symbols_.find(n);

printf( "%s:%d st %p find [%s]\n", __FILE__, __LINE__, this, n.c_str() ); fflush(stdout);
	if( it != symbols_.end() )
	{
printf( "%s:%d st %p find [%s] %p\n", __FILE__, __LINE__, this, n.c_str(), it->second ); fflush(stdout);
		return it->second;
	}

printf( "%s:%d st %p find [%s]\n", __FILE__, __LINE__, this, n.c_str() ); fflush(stdout);
	if( searchParents && ( parent_ != nullptr ) )
	{
		return parent_->find( n );
	}
printf( "%s:%d st %p find [%s] FAILED\n", __FILE__, __LINE__, this, n.c_str() ); fflush(stdout);

	return nullptr;
}

Type * SymbolTable::findType( const string & n )
{
	Symbol * sym = find(n);
	return dynamic_cast<Type *>(sym);
}

Variable * SymbolTable::findVariable( const string & n )
{
	Symbol * sym = find(n);
	return dynamic_cast<Variable *>(sym);
}

vector<FunctionType *> SymbolTable::findFunction( const string & n )
{
	Symbol * sym = find(n);
	
	FunctionType * ft = dynamic_cast<FunctionType *>(sym);

	vector<FunctionType *>	ans;

	if( ft != nullptr )
		ans.push_back(ft);

	return ans;
}

Module * SymbolTable::findModule( const string & n )
{
	Symbol * sym = find(n);
	return dynamic_cast<Module *>(sym);
}

EnumMember * SymbolTable::findEnumMember( const string & n )
{
	Symbol * sym = find(n);
	return dynamic_cast<EnumMember *>(sym);
}

/* Prepends the record to its name hash bucket and assigns the 16-bit class scope number. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
extern SdsSymbol *identifier_buckets[256];
extern int __cdecl identifier_hash(const char *identifier);
short __cdecl cxx_insert_symbol_at_scope(SdsSymbol *symbol, short insertion_scope);

short __cdecl cxx_insert_symbol_at_scope(SdsSymbol *symbol, short insertion_scope)
{
  SdsSymbol **bucket;

  bucket = &identifier_buckets[identifier_hash(symbol->name)];
  *cxx_symbol_hash_next_slot(symbol) = *bucket;
  *bucket = symbol;
  cxx_set_symbol_scope_id(symbol, insertion_scope);
  return insertion_scope;
}

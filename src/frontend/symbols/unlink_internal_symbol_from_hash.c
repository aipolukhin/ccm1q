/* Unlinks a named internal symbol from its identifier hash bucket. The hash chain is stored at offset 0x20. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
extern int __cdecl identifier_hash(const char *identifier);
extern SdsSymbol *identifier_buckets[256];
int __cdecl unlink_internal_symbol_from_hash(SdsSymbol *symbol);

int __cdecl unlink_internal_symbol_from_hash(SdsSymbol *symbol)
{
  if ( !(symbol->flags & 0x40) )
    return (int)symbol;
  if ( !symbol->name[0] )
    return 0;

  const int bucket = identifier_hash(symbol->name);
  SdsSymbol **link = &identifier_buckets[bucket];
  while ( *link )
  {
    SdsSymbol *current = *link;
    SdsSymbol **next_link = cxx_symbol_hash_next_slot(current);
    if ( current == symbol )
    {
      *link = *next_link;
      return (int)*link;
    }
    link = next_link;
  }
  return 0;
}

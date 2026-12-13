/* Unlinks newer symbols from the hash, frees their symbol-pool storage and reestablishes the saved tail. */
#include "compiler_abi.h"
#include "memory_options.h"

extern SdsSymbol *internal_symbol_tail;
int unlink_internal_symbol_from_hash(SdsSymbol *);
int vfree(char *, unsigned int);
extern SdsVirtualPool *symbol_pool;
SdsSymbol *discard_lookahead_symbols(SdsSymbol *saved_tail)
{
  internal_symbol_tail = saved_tail;
  for ( SdsSymbol *symbol = saved_tail->next; symbol; symbol = symbol->next )
    unlink_internal_symbol_from_hash(symbol);
  vfree(symbol_pool, (unsigned int)internal_symbol_tail->next);
  SdsSymbol *tail = internal_symbol_tail;
  tail->next = 0;
  return tail;
}

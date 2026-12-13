#include "compiler_abi.h"
#include "flow_lists.h"
#include "memory_options.h"
#include "symbol_kinds.h"

extern SdsVirtualPool *symbol_pool;

SdsSourceLocationRecord *allocate_location_symbol(void)
{
  /* Location entries share the symbol pool's named allocation size. */
  SdsSymbol *symbol = (SdsSymbol *)bufd_ptrs(symbol_pool, sizeof(*symbol));

  symbol->next = 0;
  symbol->payload = 0;
  symbol->lookup_scope = 0;
  symbol->generated_label = 0;
  symbol->saved_token_position = 0;
  symbol->declared_linkage = 0;
  symbol->record_class = SDS_SYMBOL_OBJECT_PIECE;
  symbol->flags = SDS_SYMBOL_HAS_TYPE_RECORD;
  symbol->type_header.kind_qualifiers = 0;
  symbol->type_header.derivation_count = 0;
  symbol->hash_next = 0;
  symbol->name[0] = 0;
  return (SdsSourceLocationRecord *)symbol;
}

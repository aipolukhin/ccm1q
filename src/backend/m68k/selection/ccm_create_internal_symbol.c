/* Allocate and link a symbol, then hash its name when requested. */
#include "compiler_abi.h"
#include "frontend_scope.h"
#include "memory_options.h"
#include "symbol_kinds.h"

size_t lib_strlen(const char *text);
extern SdsVirtualPool *symbol_pool;
extern SdsSymbol *internal_symbol_tail;
extern SdsSymbol *internal_symbol_head;
extern SdsScopeEntry *scope_stack_top;
extern char current_storage_class;
int identifier_hash(const char *identifier);
extern SdsSymbol *identifier_buckets[256];
char *lib_strcpy(char *destination, const char *source);

unsigned int *ccm_create_internal_symbol(unsigned int *symbol_out, char *name,
                                         char symbol_class, int hash_it)
{
  size_t allocation_size = name ? sizeof(SdsSymbol) + lib_strlen(name)
                                : __builtin_offsetof(SdsSymbol, type_header);
  SdsSymbol *symbol = (SdsSymbol *)bufd_ptrs(symbol_pool, allocation_size);

  *symbol_out = (unsigned int)symbol;
  if ( internal_symbol_tail )
    internal_symbol_tail->next = symbol;
  else
    internal_symbol_head = symbol;
  internal_symbol_tail = symbol;

  symbol->next = 0;
  symbol->payload = 0;
  symbol->lookup_scope = scope_stack_top->scope_number;
  symbol->generated_label = 0;
  symbol->saved_token_position = 0;
  symbol->record_class = symbol_class;
  symbol->declared_linkage = current_storage_class;
  symbol->flags = name ? SDS_SYMBOL_HAS_TYPE_RECORD : 0;
  if ( name )
  {
    symbol->type_header.kind_qualifiers = 0;
    symbol->type_header.derivation_count = 0;
    symbol->type_header.derivation_index = 0;
    symbol->hash_next = 0;
    if ( hash_it && *name )
    {
      int bucket = identifier_hash(name);
      symbol->hash_next = identifier_buckets[bucket];
      identifier_buckets[bucket] = symbol;
    }
    lib_strcpy(symbol->name, name);
  }
  return symbol_out;
}

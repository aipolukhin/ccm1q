#include "type_queries.h"

extern SdsDerivationEntry *implicit_derivations_cache;
int stack_top_mode(void);
int begin_parameter_scope(SdsSymbol *symbol);

SdsDerivationEntry *implicit_function_derivations(void)
{
  if (implicit_derivations_cache && !stack_top_mode())
    return implicit_derivations_cache;
  SdsDerivationEntry *entry = allocate_derivation_table(1);
  entry->kind_or_flags = SDS_DERIVATION_FUNCTION;
  entry->polymorphic_payload = begin_parameter_scope(0);
  if (!stack_top_mode())
    implicit_derivations_cache = entry;
  return entry;
}

#include "memory_options.h"
#include "type_queries.h"

extern SdsVirtualPool *type_part_pool;

SdsDerivationEntry *allocate_derivation_table(int entry_count)
{
  return (SdsDerivationEntry *)bufd_ptrs(type_part_pool, sizeof(SdsDerivationEntry) * entry_count);
}

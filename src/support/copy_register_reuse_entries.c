#include "compiler_abi.h"

extern SdsReuseEntry *reuse_entries;
extern SdsExpression *__cdecl trkreg(int tracked_register, SdsExpression *expression, int duplicate, char memory_class, SdsExpression *dependency_mask);
SdsReuseEntry *__cdecl copy_register_reuse_entries(int destination_register, int source_register);

SdsReuseEntry *__cdecl copy_register_reuse_entries(int destination_register, int source_register)
{
  for (SdsReuseEntry *entry = reuse_entries; entry; entry = entry->next)
    if (entry->register_id == source_register)
      trkreg(destination_register, entry->expression, 0, entry->memory_class, (SdsExpression *)entry->dependency_mask);
  return 0;
}

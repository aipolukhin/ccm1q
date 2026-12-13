/* Allocate eight bytes per derivation entry in the type-part pool. */
#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *type_part_pool;
unsigned int *__cdecl allocate_derivation_table(unsigned int *derivation_table_out, int entry_count);

unsigned int *__cdecl allocate_derivation_table(unsigned int *derivation_table_out, int entry_count)
{
  *derivation_table_out = bufd_ptrs(type_part_pool, 8 * entry_count);
  return derivation_table_out;
}

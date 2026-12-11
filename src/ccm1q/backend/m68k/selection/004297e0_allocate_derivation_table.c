/* 004297e0. Allocate eight bytes per derivation entry in the type-part pool. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *type_part_pool __asm__("DAT_004a2b2c");
_DWORD *__cdecl allocate_derivation_table(_DWORD *derivation_table_out, int entry_count) __asm__("FUN_004297e0");

_DWORD *__cdecl allocate_derivation_table(_DWORD *derivation_table_out, int entry_count)
{
  *derivation_table_out = bufd_ptrs(type_part_pool, 8 * entry_count);
  return derivation_table_out;
}

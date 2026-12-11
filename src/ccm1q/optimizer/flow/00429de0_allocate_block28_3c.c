/* 00429de0. Allocate 28 bytes from the predecessor pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *predecessor_pool __asm__("DAT_004a2b3c");
_DWORD *__cdecl allocate_block28_3c(_DWORD *allocation_out) __asm__("FUN_00429de0");

_DWORD *__cdecl allocate_block28_3c(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(predecessor_pool, 28);
  return allocation_out;
}

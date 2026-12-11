/* 004298f3. Allocate 128 bytes from the block part pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *block_part_pool __asm__("DAT_004a2b30");
_DWORD *__cdecl allocate_block128(_DWORD *allocation_out) __asm__("FUN_004298f3");

_DWORD *__cdecl allocate_block128(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 128);
  return allocation_out;
}

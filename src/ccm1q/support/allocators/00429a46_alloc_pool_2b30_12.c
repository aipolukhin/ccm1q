/* 00429a46. Allocate 12 bytes from the block part pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *block_part_pool __asm__("DAT_004a2b30");
_DWORD *__cdecl alloc_pool_2b30_12(_DWORD *allocation_out) __asm__("FUN_00429a46");

_DWORD *__cdecl alloc_pool_2b30_12(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(block_part_pool, 12);
  return allocation_out;
}

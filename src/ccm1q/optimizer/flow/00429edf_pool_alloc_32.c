/* 00429edf. Allocate 32 bytes from the tail merge pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *tail_merge_pool __asm__("DAT_004a2b58");
_DWORD *__cdecl pool_alloc_32(_DWORD *allocation_out) __asm__("FUN_00429edf");

_DWORD *__cdecl pool_alloc_32(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(tail_merge_pool, 32);
  return allocation_out;
}

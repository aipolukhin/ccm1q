/* 00429e64. Allocate 128 bytes from the member pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *member_pool __asm__("DAT_004a2b48");
_DWORD *__cdecl allocate_block128_48(_DWORD *allocation_out) __asm__("FUN_00429e64");

_DWORD *__cdecl allocate_block128_48(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(member_pool, 128);
  return allocation_out;
}

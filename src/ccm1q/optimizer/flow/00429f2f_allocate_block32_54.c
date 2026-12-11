/* 00429f2f. Allocate 32 bytes from the object reference pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *object_reference_pool __asm__("DAT_004a2b54");
_DWORD *__cdecl allocate_block32_54(_DWORD *allocation_out) __asm__("FUN_00429f2f");

_DWORD *__cdecl allocate_block32_54(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(object_reference_pool, 32);
  return allocation_out;
}

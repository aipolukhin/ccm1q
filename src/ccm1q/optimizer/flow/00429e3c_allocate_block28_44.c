/* 00429e3c. Allocate 28 bytes from the loop pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *loop_pool __asm__("DAT_004a2b44");
_DWORD *__cdecl allocate_block28_44(_DWORD *allocation_out) __asm__("FUN_00429e3c");

_DWORD *__cdecl allocate_block28_44(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(loop_pool, 28);
  return allocation_out;
}

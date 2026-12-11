/* 00429db5. Allocate 1016 bytes from the assignment pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *assignment_pool __asm__("DAT_004a2b5c");
_DWORD *__cdecl allocate_block1016(_DWORD *allocation_out) __asm__("FUN_00429db5");

_DWORD *__cdecl allocate_block1016(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(assignment_pool, 1016);
  return allocation_out;
}

/* 00429a6e. Allocate 68 bytes from the action part pool and return the output slot. */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *action_part_pool __asm__("DAT_004a2b38");
_DWORD *__cdecl alloc_pool_2b38_68(_DWORD *allocation_out) __asm__("FUN_00429a6e");

_DWORD *__cdecl alloc_pool_2b38_68(_DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(action_part_pool, 68);
  return allocation_out;
}

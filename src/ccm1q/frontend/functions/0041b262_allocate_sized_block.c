/* 0041b262 allocate_sized_block (READ: *slot = bufd_ptrs(DAT_004a2b20, size), the value the slot) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b20 __asm__("DAT_004a2b20");
_DWORD *__cdecl allocate_sized_block(int requested_bytes, _DWORD *allocation_out) __asm__("FUN_0041b262");

_DWORD *__cdecl allocate_sized_block(int requested_bytes, _DWORD *allocation_out)
{
  *allocation_out = bufd_ptrs(ccm1q_ref_004a2b20, requested_bytes);
  return allocation_out;
}

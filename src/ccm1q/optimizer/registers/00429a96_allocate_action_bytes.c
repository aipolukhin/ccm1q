/* 00429a96 allocate_action_bytes (READ: bufd_ptrs block of a given size from the action pool DAT_004a2b38) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b38 __asm__("DAT_004a2b38");
_DWORD *__cdecl allocate_action_bytes(_DWORD *result_slot, int byte_count) __asm__("FUN_00429a96");

_DWORD *__cdecl allocate_action_bytes(_DWORD *result_slot, int byte_count)
{
  *result_slot = bufd_ptrs(ccm1q_ref_004a2b38, byte_count);
  return result_slot;
}

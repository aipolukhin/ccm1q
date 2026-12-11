/* 00429e08 allocate_bitmap (READ: bufd_ptrs bitmap of n words (4n + 8 bytes) from DAT_004a2b4c) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b4c __asm__("DAT_004a2b4c");
_DWORD *__cdecl allocate_bitmap(_DWORD *result_slot, int words) __asm__("FUN_00429e08");

_DWORD *__cdecl allocate_bitmap(_DWORD *result_slot, int words)
{
  *result_slot = bufd_ptrs(ccm1q_ref_004a2b4c, 4 * words - 4 + 12);
  return result_slot;
}

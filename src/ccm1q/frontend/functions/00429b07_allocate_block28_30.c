/* 00429b07 allocate_block28_30 (READ: *slot = bufd_ptrs(DAT_004a2b30, 28) with words 0, 1, 2 and 4 cleared, the value the slot) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
_DWORD *__cdecl allocate_block28_30(_DWORD *output_slot) __asm__("FUN_00429b07");

_DWORD *__cdecl allocate_block28_30(_DWORD *output_slot)
{
  _DWORD *record; // [esp+Ch] [ebp-4h]

  *output_slot = bufd_ptrs(ccm1q_ref_004a2b30, 28);
  record = (_DWORD *)*output_slot;
  *record = 0;
  record[1] = 0;
  record[2] = 0;
  record[4] = 0;
  return output_slot;
}

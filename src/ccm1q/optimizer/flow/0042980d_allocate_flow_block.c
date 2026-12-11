/* 0042980d allocate_flow_block (READ: bufd_ptrs flow block of 144 bytes with its fields set) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
extern _DWORD __cdecl clear_quad_block(_DWORD *) __asm__("FUN_0046dd83");
extern _DWORD __cdecl clear_quad(_DWORD *) __asm__("FUN_00457d28");
_DWORD *__cdecl allocate_flow_block(_DWORD *output_slot) __asm__("FUN_0042980d");

_DWORD *__cdecl allocate_flow_block(_DWORD *output_slot)
{
  _DWORD *block; // [esp+Ch] [ebp-4h]

  *output_slot = bufd_ptrs(ccm1q_ref_004a2b30, 144);
  block = (_DWORD *)*output_slot;
  block[15] = -1;
  block[35] = 0;
  block[22] = 1;
  block[34] = 0;
  block[24] = 0;
  block[8] = 0;
  clear_quad_block(block + 25);
  clear_quad(block + 29);
  block[16] = 0;
  block[17] = 0;
  block[11] = 0;
  block[18] = -1;
  return output_slot;
}

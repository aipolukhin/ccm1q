/* 0042996c allocate_item (READ: bufd_ptrs record of 76 bytes with its fields cleared) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl bufd_ptrs(void *, int) __asm__("FUN_0048ed0d");
extern void *ccm1q_ref_004a2b38 __asm__("DAT_004a2b38");
extern _DWORD __cdecl clear_quad_block(int) __asm__("FUN_0046dd83");
extern _DWORD __cdecl clear_quad(int) __asm__("FUN_00457d28");
int *__cdecl allocate_item(int *output_slot) __asm__("FUN_0042996c");

int *__cdecl allocate_item(int *output_slot)
{
  int item; // [esp+Ch] [ebp-4h]

  *output_slot = bufd_ptrs(ccm1q_ref_004a2b38, 76);
  item = *output_slot;
  *(_DWORD *)(item + 24) = -1;
  *(_DWORD *)(item + 12) = 0;
  clear_quad_block(item + 32);
  clear_quad(item + 48);
  *(_DWORD *)(item + 28) = 0;
  *(_DWORD *)(item + 64) = 0;
  *(_DWORD *)(item + 68) = 0;
  *(_BYTE *)(item + 72) = 0;
  return output_slot;
}

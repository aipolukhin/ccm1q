/* 004574c5 current_or_listed_86c0 (READ: DAT_004b874c or on the block's +0x88 list DAT_004b86c0) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b874c __asm__("DAT_004b874c");
extern int __cdecl list_contains(_DWORD *a1, int a2) __asm__("FUN_00453dc3");
extern int ccm1q_ref_004b86c0 __asm__("DAT_004b86c0");
BOOL __cdecl current_or_listed_86c0(int block) __asm__("FUN_004574c5");

BOOL __cdecl current_or_listed_86c0(int block)
{
  return ccm1q_ref_004b874c == block || list_contains((_DWORD *)ccm1q_ref_004b86c0, block);
}

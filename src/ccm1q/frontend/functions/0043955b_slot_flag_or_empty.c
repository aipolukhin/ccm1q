/* 0043955b slot_flag_or_empty (READ: true when the slot's first byte has flag 4 or 8 or its second word is 0 (00437ce9 tests the first frame slots)) */
#include "ccm1q_raw.h"
BOOL __cdecl slot_flag_or_empty(int frame_slot) __asm__("FUN_0043955b");

BOOL __cdecl slot_flag_or_empty(int frame_slot)
{
  return (*(_BYTE *)frame_slot & 4) != 0 || (*(_BYTE *)frame_slot & 8) != 0 || *(_DWORD *)(frame_slot + 4) == 0;
}

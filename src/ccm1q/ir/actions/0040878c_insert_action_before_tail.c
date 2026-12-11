/* 0040878c insert_action_before_tail (READ: inserts before the tail and stores the current line number) */
#include "ccm1q_raw.h"
extern int last_action_kind __asm__("DAT_004b70b8");
extern int diagnostic_position __asm__("DAT_004bdcac");
int __cdecl insert_action_before_tail(_DWORD *block, int action, unsigned __int16 block_flags) __asm__("FUN_0040878c");

int __cdecl insert_action_before_tail(_DWORD *block, int action, unsigned __int16 block_flags)
{
  int result; // eax
  _DWORD *previous_action; // [esp+14h] [ebp-4h]

  last_action_kind = *(unsigned __int8 *)(action + 21);
  *(_DWORD *)action = 0;
  previous_action = *(_DWORD **)(block[5] + 4);
  *(_DWORD *)(action + 4) = previous_action;
  *(_DWORD *)action = block[5];
  if ( previous_action )
    *previous_action = action;
  else
    block[4] = action;
  *(_DWORD *)(block[5] + 4) = action;
  block[1] |= block_flags;
  result = diagnostic_position;
  **(_DWORD **)(block[5] + 12) = diagnostic_position;
  return result;
}

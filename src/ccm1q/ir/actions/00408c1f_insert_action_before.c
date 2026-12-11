/* 00408c1f insert_action_before (READ: inserts an action before a given one) */
#include "ccm1q_raw.h"
int __cdecl insert_action_before(int block, int before_action, _DWORD *action, unsigned __int16 block_flags) __asm__("FUN_00408c1f");

int __cdecl insert_action_before(int block, int before_action, _DWORD *action, unsigned __int16 block_flags)
{
  *action = before_action;
  action[1] = *(_DWORD *)(before_action + 4);
  *(_DWORD *)(before_action + 4) = action;
  if ( action[1] )
    *(_DWORD *)action[1] = action;
  else
    *(_DWORD *)(block + 16) = action;
  *(_DWORD *)(block + 4) |= block_flags;
  return block_flags;
}

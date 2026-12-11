/* 00408827 insert_action_at_head (READ: inserts an action at the block head) */
#include "ccm1q_raw.h"
int __cdecl insert_action_at_head(int block, _DWORD *action, unsigned __int16 block_flags) __asm__("FUN_00408827");

int __cdecl insert_action_at_head(int block, _DWORD *action, unsigned __int16 block_flags)
{
  int old_head; // [esp+14h] [ebp-4h]

  old_head = *(_DWORD *)(block + 16);
  *action = old_head;
  action[1] = 0;
  *(_DWORD *)(old_head + 4) = action;
  *(_DWORD *)(block + 16) = action;
  *(_DWORD *)(block + 4) |= block_flags;
  return block_flags;
}

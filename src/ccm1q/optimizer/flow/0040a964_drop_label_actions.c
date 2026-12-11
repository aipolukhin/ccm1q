/* 0040a964 drop_label_actions (READ: class-20 labels unlinked and flagged, others' +0x12 cleared) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl unlink_action(int, int *) __asm__("FUN_0040a7de");
int __cdecl drop_label_actions(int block) __asm__("FUN_0040a964");

int __cdecl drop_label_actions(int block)
{
  int result; // eax
  int label_symbol; // [esp+Ch] [ebp-Ch]
  int next_action; // [esp+10h] [ebp-8h]
  int action; // [esp+14h] [ebp-4h]

  result = *(_DWORD *)(block + 16);
  for ( action = result; action; action = next_action )
  {
    next_action = *(_DWORD *)action;
    if ( *(_BYTE *)(action + 21) == 5 )
    {
      label_symbol = *(_DWORD *)(action + 24);
      if ( *(_BYTE *)(label_symbol + 20) == 20 )
      {
        *(_DWORD *)(label_symbol + 8) |= 8u;
        unlink_action(block, (int *)action);
      }
      else
      {
        *(_WORD *)(label_symbol + 18) = 0;
      }
    }
    result = next_action;
  }
  return result;
}

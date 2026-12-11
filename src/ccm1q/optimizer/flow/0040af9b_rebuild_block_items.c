/* 0040af9b rebuild_block_items (READ: a block's item list (+0x18/+0x1c) relinked from its actions' items (+0x0c); a removed action (29) becomes a nop (20) without its item) */
#include "ccm1q_raw.h"
int *__cdecl rebuild_block_items(_DWORD *block) __asm__("FUN_0040af9b");

int *__cdecl rebuild_block_items(_DWORD *block)
{
  int *result; // eax
  int *action_with_item; // [esp+10h] [ebp-10h]
  _DWORD *item; // [esp+14h] [ebp-Ch]
  int *action; // [esp+1Ch] [ebp-4h]

  block[6] = 0;
  block[7] = 0;
  result = (int *)block[4];
  for ( action = result; action; action = (int *)*action )
  {
    action_with_item = action;
    if ( *((_BYTE *)action + 21) == 29 )
    {
      action_with_item = action;
      *((_BYTE *)action + 21) = 20;
      action[3] = 0;
    }
    item = (_DWORD *)action_with_item[3];
    if ( item )
    {
      item[3] = block;
      item[1] = 0;
      item[2] = block[7];
      if ( item[2] )
        *(_DWORD *)(item[2] + 4) = item;
      else
        block[6] = item;
      block[7] = item;
    }
    result = (int *)*action;
  }
  return result;
}

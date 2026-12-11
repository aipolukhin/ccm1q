/* 0046339c find_block_objects (READ: find_obj_an for each action of a block with an item, kind 30 skipped) */
#include "ccm1q_raw.h"
extern int __cdecl find_obj_an(int, int) __asm__("FUN_004633fd");
int __cdecl find_block_objects(int objects_block) __asm__("FUN_0046339c");

int __cdecl find_block_objects(int objects_block)
{
  int result; // eax
  int block_action; // [esp+Ch] [ebp-4h]

  result = *(_DWORD *)(objects_block + 16);
  for ( block_action = result; block_action; block_action = *(_DWORD *)block_action )
  {
    if ( *(_BYTE *)(block_action + 21) != 30 )
    {
      if ( *(_DWORD *)(block_action + 12) )
        find_obj_an(objects_block, block_action);
    }
    result = *(_DWORD *)block_action;
  }
  return result;
}

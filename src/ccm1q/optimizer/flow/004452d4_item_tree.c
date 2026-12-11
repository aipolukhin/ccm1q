/* 004452d4 item_tree (READ: a lifetime item's tree: its action's +0x18 for kinds 1..3, the block's exit tree for a block end (23)) */
#include "ccm1q_raw.h"
int __cdecl item_tree(int item_address) __asm__("FUN_004452d4");

int __cdecl item_tree(int item_address)
{
  int block_address; // [esp+14h] [ebp-8h]
  int action_address; // [esp+18h] [ebp-4h]

  action_address = *(_DWORD *)(item_address + 16);
  if ( !*(_BYTE *)(action_address + 21) )
    return 0;
  if ( *(unsigned __int8 *)(action_address + 21) <= 3u )
    return *(_DWORD *)(action_address + 24);
  if ( *(_BYTE *)(action_address + 21) != 23 )
    return 0;
  block_address = *(_DWORD *)(item_address + 12);
  if ( *(unsigned __int8 *)(block_address + 36) >= 3u && (*(unsigned __int8 *)(block_address + 36) <= 5u || *(_BYTE *)(block_address + 36) == 7) )
    return *(_DWORD *)(block_address + 48);
  else
    return 0;
}

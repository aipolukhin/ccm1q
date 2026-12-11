/* 0045a397 split_calls_in_tree (READ: split_calls per tree: 0045a44b then 0045a685, recursive) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl find_argument_sequence(int, _BYTE *) __asm__("FUN_0045a44b");
extern _DWORD __cdecl split_argument_sequence(_DWORD, int, _DWORD, _DWORD) __asm__("FUN_0045a685");
int __cdecl split_calls_in_tree(_DWORD *block_slot, int split_item, int tree) __asm__("FUN_0045a397");

int __cdecl split_calls_in_tree(_DWORD *block_slot, int split_item, int tree)
{
  int split_any; // [esp+Ch] [ebp-Ch]
  int sequence; // [esp+10h] [ebp-8h]
  _BYTE marked_byte[4]; // [esp+14h] [ebp-4h] BYREF

  sequence = find_argument_sequence(tree, marked_byte);
  if ( marked_byte[0] )
  {
    *(_BYTE *)(split_item + 20) |= 4u;
    split_any = 1;
  }
  else
  {
    split_any = 0;
  }
  if ( sequence )
  {
    split_any = 1;
    *block_slot = split_argument_sequence(*block_slot, split_item, *(_DWORD *)(sequence + 28), 0);
    split_calls_in_tree(block_slot, split_item, *(_DWORD *)(sequence + 32));
    *(_BYTE *)(sequence + 10) = 31;
    *(_DWORD *)(sequence + 28) = *(_DWORD *)(sequence + 32);
  }
  return split_any;
}

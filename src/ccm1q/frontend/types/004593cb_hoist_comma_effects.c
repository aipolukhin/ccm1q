/* 004593cb hoist_comma_effects (READ: a comma's left operand added as an expression statement (bb_aen_blk) before the tree, down the tree's children (not under a call's arguments)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate *__cdecl bb_aen_blk(int, int, int) __asm__("FUN_00407e21");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl hoist_comma_effects(int *block_slot, int tree, int parent_opcode) __asm__("FUN_004593cb");

int __cdecl hoist_comma_effects(int *block_slot, int tree, int parent_opcode)
{
  _DWORD cast_type[2]; // [esp+14h] [ebp-24h] BYREF
  _DWORD *cast_tail; // [esp+1Ch] [ebp-1Ch]
  _DWORD *cast_operand; // [esp+20h] [ebp-18h]
  int hoisted_right; // [esp+24h] [ebp-14h]
  _DWORD comma_type[2]; // [esp+28h] [ebp-10h] BYREF
  _DWORD *comma_tail; // [esp+30h] [ebp-8h]
  int tree_opcode; // [esp+34h] [ebp-4h]

  tree_opcode = *(char *)(tree + 10);
  if ( tree_opcode == 49 )
  {
    if ( (backend_opcode_class_flags[parent_opcode] & 2) != 0 || parent_opcode == 50 || parent_opcode == 33 )
    {
      return tree;
    }
    else
    {
      bb_aen_blk(*block_slot, *(_DWORD *)(tree + 28), 0);
      copy_words8(comma_type, (_DWORD *)tree);
      comma_tail = *(_DWORD **)(tree + 32);
      if ( !header_is_void(comma_type) )
        copy_words8(comma_tail, comma_type);
      return hoist_comma_effects(block_slot, comma_tail, tree_opcode);
    }
  }
  else if ( tree_opcode == 50 )
  {
    hoisted_right = hoist_comma_effects(block_slot, *(_DWORD *)(tree + 32), 50);
    *(_DWORD *)(tree + 32) = hoisted_right;
    *(_DWORD *)(tree + 28) = hoist_comma_effects(block_slot, *(_DWORD *)(tree + 28), tree_opcode);
    return tree;
  }
  else if ( tree_opcode == 33 && (*(_WORD *)(tree + 8) & 0x40) == 0 && (cast_operand = *(_DWORD **)(tree + 28), *((_BYTE *)cast_operand + 10) == 49) )
  {
    bb_aen_blk(*block_slot, cast_operand[7], 0);
    copy_words8(cast_type, cast_operand);
    cast_tail = (_DWORD *)cast_operand[8];
    if ( !header_is_void(cast_type) )
      copy_words8(cast_tail, cast_type);
    *(_DWORD *)(tree + 28) = cast_tail;
    return hoist_comma_effects(block_slot, tree, parent_opcode);
  }
  else if ( (backend_opcode_class_flags[tree_opcode] & 0x10) != 0 )
  {
    return tree;
  }
  else if ( (backend_opcode_class_flags[tree_opcode] & 0x20) != 0 )
  {
    *(_DWORD *)(tree + 28) = hoist_comma_effects(block_slot, *(_DWORD *)(tree + 28), tree_opcode);
    return tree;
  }
  else
  {
    if ( (backend_opcode_class_flags[tree_opcode] & 0x40) != 0 )
    {
      *(_DWORD *)(tree + 28) = hoist_comma_effects(block_slot, *(_DWORD *)(tree + 28), tree_opcode);
      *(_DWORD *)(tree + 32) = hoist_comma_effects(block_slot, *(_DWORD *)(tree + 32), tree_opcode);
    }
    return tree;
  }
}

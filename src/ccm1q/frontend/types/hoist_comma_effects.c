#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsAction *__cdecl bb_aen_blk(int, int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl header_is_void(unsigned char *);
int __cdecl hoist_comma_effects(int *block_slot, int tree, int parent_opcode);

int __cdecl hoist_comma_effects(int *block_slot, int tree, int parent_opcode)
{
  unsigned int cast_type[2];
  unsigned int *cast_tail;
  unsigned int *cast_operand;
  int hoisted_right;
  unsigned int comma_type[2];
  unsigned int *comma_tail;
  int tree_opcode;

  tree_opcode = (char)((const SdsExpression *)tree)->opcode;
  if ( tree_opcode == EXPR_COMMA )
  {
    if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_CALL) != 0 || parent_opcode == EXPR_COMMA_KEEP_OPERANDS || parent_opcode == EXPR_PUSH_ARGUMENT )
    {
      return tree;
    }
    else
    {
      bb_aen_blk(*block_slot, *(unsigned int *)(tree + 28), 0);
      copy_words8(comma_type, (unsigned int *)tree);
      comma_tail = *(unsigned int **)(tree + 32);
      if ( !header_is_void(comma_type) )
        copy_words8(comma_tail, comma_type);
      return hoist_comma_effects(block_slot, comma_tail, tree_opcode);
    }
  }
  else if ( tree_opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    hoisted_right = hoist_comma_effects(block_slot, *(unsigned int *)(tree + 32), 50);
    *(unsigned int *)(tree + 32) = hoisted_right;
    *(unsigned int *)(tree + 28) = hoist_comma_effects(block_slot, *(unsigned int *)(tree + 28), tree_opcode);
    return tree;
  }
  else if ( tree_opcode == EXPR_PUSH_ARGUMENT && (*(unsigned short *)(tree + 8) & 0x40) == 0 && (cast_operand = *(unsigned int **)(tree + 28), *((unsigned char *)cast_operand + 10) == 49) )
  {
    bb_aen_blk(*block_slot, cast_operand[7], 0);
    copy_words8(cast_type, cast_operand);
    cast_tail = (unsigned int *)cast_operand[8];
    if ( !header_is_void(cast_type) )
      copy_words8(cast_tail, cast_type);
    *(unsigned int *)(tree + 28) = cast_tail;
    return hoist_comma_effects(block_slot, tree, parent_opcode);
  }
  else if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_LEAF) != 0 )
  {
    return tree;
  }
  else if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_UNARY) != 0 )
  {
    *(unsigned int *)(tree + 28) = hoist_comma_effects(block_slot, *(unsigned int *)(tree + 28), tree_opcode);
    return tree;
  }
  else
  {
    if ( (backend_opcode_class_flags[tree_opcode] & EXPR_CLASS_BINARY) != 0 )
    {
      *(unsigned int *)(tree + 28) = hoist_comma_effects(block_slot, *(unsigned int *)(tree + 28), tree_opcode);
      *(unsigned int *)(tree + 32) = hoist_comma_effects(block_slot, *(unsigned int *)(tree + 32), tree_opcode);
    }
    return tree;
  }
}

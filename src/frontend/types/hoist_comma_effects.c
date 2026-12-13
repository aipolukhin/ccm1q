#include "compiler_abi.h"
#include "compiler_operators.h"
#include "expression_splitting.h"

SdsAction *bb_aen_blk(int block, SdsExpression *tree, int split_effects);
int header_is_void(unsigned char *header_bytes);

SdsExpression *hoist_comma_effects(int *block_slot, SdsExpression *tree, int parent_opcode)
{
  const int opcode = tree->opcode;
  if ( opcode == EXPR_COMMA )
  {
    if ( (backend_opcode_class_flags[parent_opcode] & EXPR_CLASS_CALL) != 0
      || parent_opcode == EXPR_COMMA_KEEP_OPERANDS || parent_opcode == EXPR_PUSH_ARGUMENT )
      return tree;
    bb_aen_blk(*block_slot, (SdsExpression *)tree->value_or_left, 0);
    SdsExpression *tail = (SdsExpression *)tree->high_word_or_right;
    if ( !header_is_void((unsigned char *)&tree->type_header) )
      tail->type_header = tree->type_header;
    return hoist_comma_effects(block_slot, tail, opcode);
  }
  if ( opcode == EXPR_COMMA_KEEP_OPERANDS )
  {
    tree->high_word_or_right = (unsigned int)hoist_comma_effects(block_slot, (SdsExpression *)tree->high_word_or_right, opcode);
    tree->value_or_left = (unsigned int)hoist_comma_effects(block_slot, (SdsExpression *)tree->value_or_left, opcode);
    return tree;
  }
  if ( opcode == EXPR_PUSH_ARGUMENT && !(tree->flags & EXPR_ARGUMENT_CLASS_COPY) )
  {
    SdsExpression *operand = (SdsExpression *)tree->value_or_left;
    if ( operand->opcode == EXPR_COMMA )
    {
      bb_aen_blk(*block_slot, (SdsExpression *)operand->value_or_left, 0);
      SdsExpression *tail = (SdsExpression *)operand->high_word_or_right;
      if ( !header_is_void((unsigned char *)&operand->type_header) )
        tail->type_header = operand->type_header;
      tree->value_or_left = (unsigned int)tail;
      return hoist_comma_effects(block_slot, tree, parent_opcode);
    }
  }
  unsigned int opcode_class = backend_opcode_class_flags[opcode];
  if ( opcode_class & EXPR_CLASS_LEAF )
    return tree;
  if ( opcode_class & (EXPR_CLASS_UNARY | EXPR_CLASS_BINARY) )
    tree->value_or_left = (unsigned int)hoist_comma_effects(block_slot, (SdsExpression *)tree->value_or_left, opcode);
  if ( (opcode_class & EXPR_CLASS_BINARY) && !(opcode_class & EXPR_CLASS_UNARY) )
    tree->high_word_or_right = (unsigned int)hoist_comma_effects(block_slot, (SdsExpression *)tree->high_word_or_right, opcode);
  return tree;
}

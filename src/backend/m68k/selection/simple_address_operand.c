#include "compiler_abi.h"
#include "type_queries.h"
#include "compiler_operators.h"

int ccm_is_address_register_id(int register_id);
int leaf_operand_class(SdsExpression *node, void **payload_output);
int simple_address_operand(SdsExpression *node)
{
  SdsExpression *left_operand;
  SdsExpression *right_operand;
  SdsExpression *right_offset;
  SdsExpression *left_offset;

  if ( (ccm_header_is_integer(&node->type_header) || header_is_pointer(&node->type_header)) && node->opcode == EXPR_ADD )
  {
    left_operand = node->left_operand;
    if ( left_operand->opcode == EXPR_REGISTER && ccm_is_address_register_id(left_operand->value_or_left) )
    {
      right_offset = node->right_operand;
      if ( right_offset->opcode == EXPR_CONSTANT )
        return 1;
      if ( right_offset->opcode == EXPR_CONVERT && (right_offset->left_operand)->opcode == EXPR_SYMBOL )
        return 1;
    }
    else
    {
      right_operand = node->right_operand;
      if ( right_operand->opcode == EXPR_REGISTER && ccm_is_address_register_id(right_operand->value_or_left) )
      {
        left_offset = node->left_operand;
        if ( left_offset->opcode == EXPR_CONSTANT )
          return 1;
        if ( left_offset->opcode == EXPR_CONVERT && (left_offset->left_operand)->opcode == EXPR_SYMBOL )
          return 1;
      }
    }
  }
  return leaf_operand_class(node, 0) != -2 && (node->opcode != EXPR_CONSTANT || !ccm_header_is_floating(node));
}

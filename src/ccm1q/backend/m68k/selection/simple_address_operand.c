#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ccm_is_address_register_id(int register_id);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl leaf_operand_class(SdsExpression *node, void **payload_output);
extern int __cdecl ccm_header_is_floating(unsigned char *);
int __cdecl simple_address_operand(SdsExpression *node);

int __cdecl simple_address_operand(SdsExpression *node)
{
  SdsExpression *left_operand;
  SdsExpression *right_operand;
  SdsExpression *right_offset;
  SdsExpression *left_offset;

  if ( (ccm_header_is_integer(&node->type_header) || header_is_pointer(&node->type_header)) && node->opcode == EXPR_ADD )
  {
    left_operand = (SdsExpression *)node->value_or_left;
    if ( left_operand->opcode == EXPR_REGISTER && ccm_is_address_register_id(left_operand->value_or_left) )
    {
      right_offset = (SdsExpression *)node->high_word_or_right;
      if ( right_offset->opcode == EXPR_CONSTANT )
        return 1;
      if ( right_offset->opcode == EXPR_CONVERT && *(unsigned char *)(right_offset->value_or_left + 10) == 12 )
        return 1;
    }
    else
    {
      right_operand = (SdsExpression *)node->high_word_or_right;
      if ( right_operand->opcode == EXPR_REGISTER && ccm_is_address_register_id(right_operand->value_or_left) )
      {
        left_offset = (SdsExpression *)node->value_or_left;
        if ( left_offset->opcode == EXPR_CONSTANT )
          return 1;
        if ( left_offset->opcode == EXPR_CONVERT && *(unsigned char *)(left_offset->value_or_left + 10) == 12 )
          return 1;
      }
    }
  }
  return leaf_operand_class(node, 0) != -2 && (node->opcode != EXPR_CONSTANT || !ccm_header_is_floating(node));
}

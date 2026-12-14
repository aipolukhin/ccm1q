#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void reset_expression_rewrite_state(SdsExpression *node)
{
  int opcode;

  if ( node )
  {
    node->flags &= ~EXPR_CLEAR_ON_REWRITE;
    reset_expression_rewrite_state(node->effects_before_value);
    opcode = (char)node->opcode;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      reset_expression_rewrite_state(node->left_operand);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        reset_expression_rewrite_state(node->right_operand);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        reset_expression_rewrite_state(node->third_operand);
    }
  }
}

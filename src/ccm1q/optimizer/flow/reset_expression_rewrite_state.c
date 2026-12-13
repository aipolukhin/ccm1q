#include "compiler_abi.h"
#include "compiler_operators.h"
void __cdecl reset_expression_rewrite_state(int node_address);

void __cdecl reset_expression_rewrite_state(int node_address)
{
  SdsExpression *node = (SdsExpression *)node_address;
  int opcode;

  if ( node )
  {
    node->flags &= ~EXPR_CLEAR_ON_REWRITE;
    reset_expression_rewrite_state(node->pending_effects);
    opcode = (char)node->opcode;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      reset_expression_rewrite_state(node->value_or_left);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        reset_expression_rewrite_state(node->high_word_or_right);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        reset_expression_rewrite_state(node->flags_or_third);
    }
  }
}

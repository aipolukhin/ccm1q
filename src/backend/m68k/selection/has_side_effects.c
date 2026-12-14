#include "compiler_abi.h"
#include "type_queries.h"
#include "compiler_operators.h"
#include "expression_operands.h"

int ccm1q_table_failure(char *Format, int);
extern char str_has_effects[];
int has_side_effects(const SdsExpression *node)
{
  int visited_opcode;

  if ( !node )
    return 0;
  if ( node->effects_before_value )
    return 1;
  visited_opcode = (char)node->opcode;
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_DIRECT_EFFECT) != 0
    || visited_opcode == EXPR_INDIRECTION && pointer_access_is_volatile(&node->left_operand->type_header)
    || visited_opcode == EXPR_INLINE_CALL_RESULT
    || visited_opcode == EXPR_DECREMENT_IN_PLACE
    || visited_opcode == EXPR_INCREMENT_IN_PLACE
    || visited_opcode == EXPR_PUSH_ARGUMENT )
  {
    return 1;
  }
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_UNARY) != 0 )
    return has_side_effects(node->left_operand);
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_BINARY) != 0 )
  {
    if ( has_side_effects(node->left_operand) )
      return 1;
    else
      return has_side_effects(node->right_operand);
  }
  else if ( visited_opcode == EXPR_CONDITIONAL || visited_opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    if ( has_side_effects(node->right_operand) )
    {
      return 1;
    }
    else
    {
      if ( !has_side_effects(node->third_operand) )
        return has_side_effects(node->left_operand);
      return 1;
    }
  }
  else
  {
    return ccm1q_table_failure(str_has_effects, visited_opcode);
  }
}

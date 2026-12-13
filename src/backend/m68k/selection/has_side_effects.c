#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl ispvol(int);
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_has_effects[];
int __cdecl has_side_effects(int tree);

int __cdecl has_side_effects(int tree)
{
  const SdsExpression *node = (const SdsExpression *)tree;
  int visited_opcode;

  if ( !node )
    return 0;
  if ( node->pending_effects )
    return 1;
  visited_opcode = (char)node->opcode;
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_DIRECT_EFFECT) != 0
    || visited_opcode == EXPR_INDIRECTION && ispvol(node->value_or_left)
    || visited_opcode == EXPR_INLINE_CALL_RESULT
    || visited_opcode == EXPR_DECREMENT_IN_PLACE
    || visited_opcode == EXPR_INCREMENT_IN_PLACE
    || visited_opcode == EXPR_PUSH_ARGUMENT )
  {
    return 1;
  }
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_UNARY) != 0 )
    return has_side_effects(node->value_or_left);
  if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_BINARY) != 0 )
  {
    if ( has_side_effects(node->value_or_left) )
      return 1;
    else
      return has_side_effects(node->high_word_or_right);
  }
  else if ( visited_opcode == EXPR_CONDITIONAL || visited_opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    if ( has_side_effects(node->high_word_or_right) )
    {
      return 1;
    }
    else
    {
      if ( !has_side_effects(node->flags_or_third) )
        return has_side_effects(node->value_or_left);
      return 1;
    }
  }
  else
  {
    return ccm1q_table_failure(str_has_effects, visited_opcode);
  }
}

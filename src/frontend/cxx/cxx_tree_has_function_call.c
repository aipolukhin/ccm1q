/* Checks for a function call using the opcode flags and visits only the operand slots allowed for each node. */
#include "compiler_abi.h"
#include "compiler_operators.h"
int __cdecl cxx_tree_has_function_call(SdsExpression *expression);

int __cdecl cxx_tree_has_function_call(SdsExpression *expression)
{
  int node_opcode;

  if ( !expression )
    return 0;
  node_opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[node_opcode] & EXPR_CLASS_LEAF) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[node_opcode] & EXPR_CLASS_CALL) != 0 )
    return 1;
  if ( cxx_tree_has_function_call((SdsExpression *)expression->value_or_left) )
    return 1;
  if ( (backend_opcode_class_flags[node_opcode] & EXPR_CLASS_UNARY) == 0 && cxx_tree_has_function_call((SdsExpression *)expression->high_word_or_right) )
    return 1;
  return (node_opcode == EXPR_CONDITIONAL || node_opcode == EXPR_CONDITIONAL_EFFECTS) && cxx_tree_has_function_call((SdsExpression *)expression->flags_or_third);
}

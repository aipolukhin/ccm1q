/* Walks pending expressions and operands, replacing each matching symbol node with its own clone of the replacement tree. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

int poll_break(void);
extern int poll_break_counter;
SdsExpression *cxx_replace_symbol_in_expression(SdsExpression *expression, const SdsSymbol *symbol, SdsExpression *replacement, int *replaced)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  *replaced = 0;
  if ( !expression )
    return 0;

  int child_replaced;
  SdsExpression *child = cxx_replace_symbol_in_expression(expression->effects_before_value, symbol, replacement, &child_replaced);
  if ( child_replaced )
    expression->effects_before_value = child;
  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
  {
    if ( opcode == EXPR_VARIABLE && expression->symbol == symbol )
    {
      *replaced = 1;
      return copy_expression_tree((unsigned int *)replacement);
    }
    return expression;
  }
  child = cxx_replace_symbol_in_expression(expression->left_operand, symbol, replacement, &child_replaced);
  if ( child_replaced )
    expression->left_operand = child;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
  {
    child = cxx_replace_symbol_in_expression(expression->right_operand, symbol, replacement, &child_replaced);
    if ( child_replaced )
      expression->right_operand = child;
  }
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    child = cxx_replace_symbol_in_expression(expression->third_operand, symbol, replacement, &child_replaced);
    if ( child_replaced )
      expression->third_operand = child;
  }
  return expression;
}

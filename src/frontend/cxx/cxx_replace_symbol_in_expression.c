/* Walks pending expressions and operands, replacing each matching symbol node with its own clone of the replacement tree. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break(void);
extern int poll_break_counter;
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
SdsExpression *__cdecl cxx_replace_symbol_in_expression(SdsExpression *expression, const SdsSymbol *symbol, SdsExpression *replacement, int *replaced);

SdsExpression *__cdecl cxx_replace_symbol_in_expression(SdsExpression *expression, const SdsSymbol *symbol, SdsExpression *replacement, int *replaced)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  *replaced = 0;
  if ( !expression )
    return 0;

  int child_replaced;
  SdsExpression *child = cxx_replace_symbol_in_expression((SdsExpression *)expression->pending_effects, symbol, replacement, &child_replaced);
  if ( child_replaced )
    expression->pending_effects = (unsigned int)child;
  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
  {
    if ( opcode == EXPR_VARIABLE && (SdsSymbol *)expression->value_or_left == symbol )
    {
      *replaced = 1;
      return (SdsExpression *)copy_expression_tree((unsigned int *)replacement);
    }
    return expression;
  }
  child = cxx_replace_symbol_in_expression((SdsExpression *)expression->value_or_left, symbol, replacement, &child_replaced);
  if ( child_replaced )
    expression->value_or_left = (unsigned int)child;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
  {
    child = cxx_replace_symbol_in_expression((SdsExpression *)expression->high_word_or_right, symbol, replacement, &child_replaced);
    if ( child_replaced )
      expression->high_word_or_right = (unsigned int)child;
  }
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    child = cxx_replace_symbol_in_expression((SdsExpression *)expression->flags_or_third, symbol, replacement, &child_replaced);
    if ( child_replaced )
      expression->flags_or_third = (unsigned int)child;
  }
  return expression;
}

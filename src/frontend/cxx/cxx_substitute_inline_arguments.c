/* Rebinds symbol leaves or substitutes a fresh argument tree for reads of an inline formal, preserving the original type and expression flags. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break(void);
extern int poll_break_counter;
extern int __cdecl find_flagged_symbol(int, int, int);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
SdsExpression *__cdecl cxx_substitute_inline_arguments(SdsExpression *expression, SdsSymbol *const *formals, SdsExpression *const *arguments, int argument_count, int *replaced);

SdsExpression *__cdecl cxx_substitute_inline_arguments(SdsExpression *expression, SdsSymbol *const *formals, SdsExpression *const *arguments, int argument_count, int *replaced)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  *replaced = 0;
  if ( !expression )
    return 0;

  int child_replaced;
  SdsExpression *child = cxx_substitute_inline_arguments((SdsExpression *)expression->pending_effects, formals, arguments, argument_count, &child_replaced);
  if ( child_replaced )
    expression->pending_effects = (unsigned int)child;
  SdsSymbol *symbol;
  const int use = find_flagged_symbol((int)expression, (int)&symbol, 0x200);
  if ( use == 1 && expression->opcode == EXPR_VARIABLE )
  {
    for ( int index = 0; index < argument_count; ++index )
    {
      if ( formals[index] == symbol )
      {
        const SdsExpression *address = (const SdsExpression *)arguments[index]->value_or_left;
        SdsSymbol *argument_symbol = (SdsSymbol *)address->value_or_left;
        expression->value_or_left = (unsigned int)argument_symbol;
        argument_symbol->flags |= 0x400;
        break;
      }
    }
  }
  else if ( use == 2 && ((const SdsExpression *)expression->value_or_left)->opcode == EXPR_VARIABLE )
  {
    for ( int index = 0; index < argument_count; ++index )
    {
      if ( formals[index] == symbol )
      {
        *replaced = 1;
        SdsExpression *argument_copy = (SdsExpression *)copy_expression_tree((unsigned int *)arguments[index]);
        if ( (expression->flags & 4) != 0 )
        {
          argument_copy->flags |= 4;
          argument_copy->saved_type_class = expression->saved_type_class;
        }
        copy_words8((unsigned int *)&argument_copy->type_header, (const unsigned int *)&expression->type_header);
        return argument_copy;
      }
    }
  }

  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
    return expression;
  child = cxx_substitute_inline_arguments((SdsExpression *)expression->value_or_left, formals, arguments, argument_count, &child_replaced);
  if ( child_replaced )
    expression->value_or_left = (unsigned int)child;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
  {
    child = cxx_substitute_inline_arguments((SdsExpression *)expression->high_word_or_right, formals, arguments, argument_count, &child_replaced);
    if ( child_replaced )
      expression->high_word_or_right = (unsigned int)child;
  }
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
  {
    child = cxx_substitute_inline_arguments((SdsExpression *)expression->flags_or_third, formals, arguments, argument_count, &child_replaced);
    if ( child_replaced )
      expression->flags_or_third = (unsigned int)child;
  }
  return expression;
}

/* Marks actual arguments that need temporaries when an inline body uses their formals. The single external caller discards EAX. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break(void);
extern int poll_break_counter;
extern int __cdecl find_flagged_symbol(int, int, int);
void __cdecl cxx_mark_inline_arguments(const SdsExpression *expression, SdsSymbol *const *formals, int *needs_temporary, int argument_count);

void __cdecl cxx_mark_inline_arguments(const SdsExpression *expression, SdsSymbol *const *formals, int *needs_temporary, int argument_count)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  if ( !expression )
    return;

  cxx_mark_inline_arguments((const SdsExpression *)expression->pending_effects, formals, needs_temporary, argument_count);
  SdsSymbol *symbol;
  const int use = find_flagged_symbol((int)expression, (int)&symbol, 0x200);
  if ( use == 2 && ((const SdsExpression *)expression->value_or_left)->opcode == EXPR_VARIABLE )
    return;
  if ( use == 1 || use == 2 )
  {
    for ( int index = 0; index < argument_count; ++index )
    {
      if ( formals[index] == symbol )
      {
        needs_temporary[index] = 1;
        break;
      }
    }
  }

  const int opcode = (signed char)expression->opcode;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
    return;
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_ASSIGNMENT) != 0 )
  {
    /* Preserve the original right-first handling of the destination operand. */
    cxx_mark_inline_arguments((const SdsExpression *)expression->high_word_or_right, formals, needs_temporary, argument_count);
    const SdsExpression *left = (const SdsExpression *)expression->value_or_left;
    const int destination_use = find_flagged_symbol((int)left, (int)&symbol, 0x200);
    if ( destination_use == 0 || destination_use == 1 )
      cxx_mark_inline_arguments(left, formals, needs_temporary, argument_count);
    else if ( destination_use == 2 )
    {
      for ( int index = 0; index < argument_count; ++index )
      {
        if ( formals[index] == symbol )
        {
          needs_temporary[index] = 1;
          return;
        }
      }
    }
    return;
  }
  cxx_mark_inline_arguments((const SdsExpression *)expression->value_or_left, formals, needs_temporary, argument_count);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
    cxx_mark_inline_arguments((const SdsExpression *)expression->high_word_or_right, formals, needs_temporary, argument_count);
  if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
    cxx_mark_inline_arguments((const SdsExpression *)expression->flags_or_third, formals, needs_temporary, argument_count);
}

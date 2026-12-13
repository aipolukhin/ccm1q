/* Mark actual arguments whose inline formals require temporary storage. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
#include "symbol_operands.h"

int poll_break(void);
extern int poll_break_counter;
void cxx_mark_inline_arguments(const SdsExpression *expression, SdsSymbol *const *formals, int *needs_temporary, int argument_count)
{
  if ( (unsigned int)++poll_break_counter >= 10 )
    poll_break();
  if ( !expression )
    return;

  cxx_mark_inline_arguments((const SdsExpression *)expression->pending_effects, formals, needs_temporary, argument_count);
  SdsSymbol *symbol;
  const enum SdsSymbolOperand use = find_flagged_symbol(expression, &symbol, SDS_SYMBOL_FORMAL_PARAMETER);
  if ( use == SDS_INDIRECT_SYMBOL_OPERAND && ((const SdsExpression *)expression->value_or_left)->opcode == EXPR_VARIABLE )
    return;
  if ( use == SDS_DIRECT_SYMBOL_OPERAND || use == SDS_INDIRECT_SYMBOL_OPERAND )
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
    /* Visit the right operand before recording uses of the destination. */
    cxx_mark_inline_arguments((const SdsExpression *)expression->high_word_or_right, formals, needs_temporary, argument_count);
    const SdsExpression *left = (const SdsExpression *)expression->value_or_left;
    const enum SdsSymbolOperand destination_use = find_flagged_symbol(left, &symbol, SDS_SYMBOL_FORMAL_PARAMETER);
    if ( destination_use == SDS_NO_SYMBOL_OPERAND || destination_use == SDS_DIRECT_SYMBOL_OPERAND )
      cxx_mark_inline_arguments(left, formals, needs_temporary, argument_count);
    else if ( destination_use == SDS_INDIRECT_SYMBOL_OPERAND )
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

#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_operands.h"

enum SdsSymbolOperand find_flagged_symbol(const SdsExpression *node, SdsSymbol **symbol_out,
                                          unsigned int flags_mask)
{
  const SdsExpression *variable;

  if ( node->opcode == EXPR_INDIRECTION )
  {
    SdsSymbol *underlying_symbol;
    if ( find_flagged_symbol((const SdsExpression *)node->value_or_left,
                            &underlying_symbol, flags_mask) == SDS_DIRECT_SYMBOL_OPERAND )
    {
      *symbol_out = underlying_symbol;
      return SDS_INDIRECT_SYMBOL_OPERAND;
    }
    return SDS_NO_SYMBOL_OPERAND;
  }

  if ( node->opcode == EXPR_VARIABLE )
  {
    variable = node;
  }
  else if ( node->opcode == EXPR_ADD )
  {
    const SdsExpression *left = (const SdsExpression *)node->value_or_left;
    const SdsExpression *right = (const SdsExpression *)node->high_word_or_right;
    if ( left->opcode == EXPR_CONSTANT && right->opcode == EXPR_VARIABLE )
      variable = right;
    else if ( right->opcode == EXPR_CONSTANT && left->opcode == EXPR_VARIABLE )
      variable = left;
    else
      return SDS_NO_SYMBOL_OPERAND;
  }
  else
  {
    return SDS_NO_SYMBOL_OPERAND;
  }

  *symbol_out = (SdsSymbol *)variable->value_or_left;
  return (*symbol_out)->flags & flags_mask ? SDS_DIRECT_SYMBOL_OPERAND : SDS_NO_SYMBOL_OPERAND;
}

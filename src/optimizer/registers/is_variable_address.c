#include "compiler_abi.h"
#include "compiler_operators.h"
#include "object_uses.h"
#include "symbol_kinds.h"

int is_variable_address(const SdsExpression *tree, SdsSymbol **symbol_out)
{
  const SdsExpression *variable = tree;
  if ( tree->opcode == EXPR_ADD )
  {
    const SdsExpression *left = (const SdsExpression *)tree->value_or_left;
    const SdsExpression *right = (const SdsExpression *)tree->high_word_or_right;
    if ( left->opcode == EXPR_CONSTANT && right->opcode == EXPR_VARIABLE )
      variable = right;
    else if ( right->opcode == EXPR_CONSTANT && left->opcode == EXPR_VARIABLE )
      variable = left;
  }

  if ( variable->opcode == EXPR_VARIABLE )
  {
    SdsSymbol *symbol = (SdsSymbol *)variable->value_or_left;
    if ( symbol_out )
      *symbol_out = symbol;
    symbol->flags |= SDS_SYMBOL_ANALYZED_OPERAND;
    return 1;
  }
  if ( symbol_out )
    *symbol_out = 0;
  return 0;
}

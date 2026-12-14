#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

int is_flagged_variable_indirection(int node_address)
{
  const SdsExpression *node = (const SdsExpression *)node_address;

  if ( !node )
    return 0;
  if ( node->opcode == EXPR_INDIRECTION )
  {
    const SdsExpression *address = (const SdsExpression *)node->value_or_left;
    if ( address->opcode == EXPR_VARIABLE &&
         (((const SdsSymbol *)address->value_or_left)->flags & SDS_SYMBOL_TEMPORARY) != 0 )
      return 1;
  }
  return 0;
}

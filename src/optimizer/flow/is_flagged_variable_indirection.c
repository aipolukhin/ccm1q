#include "compiler_abi.h"
#include "fold_analysis.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

int is_flagged_variable_indirection(const SdsExpression *node)
{

  if ( !node )
    return 0;
  if ( node->opcode == EXPR_INDIRECTION )
  {
    const SdsExpression *address = node->left_operand;
    if ( address->opcode == EXPR_VARIABLE &&
         ((address->symbol)->flags & SDS_SYMBOL_TEMPORARY) != 0 )
      return 1;
  }
  return 0;
}

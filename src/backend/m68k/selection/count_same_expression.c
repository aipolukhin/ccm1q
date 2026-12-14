#include "compiler_abi.h"
#include "expression_operands.h"

void count_same_expression(SdsExpression *node)
{
  if ( same_expression(node, same_expression_target) )
  {
    if ( !same_expression_count )
      first_same_expression = node;
    ++same_expression_count;
  }
}

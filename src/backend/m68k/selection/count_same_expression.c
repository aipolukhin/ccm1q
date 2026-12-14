#include "compiler_abi.h"
#include "expression_operands.h"

extern int first_same_expression;
extern int same_expression_count;
extern int same_expression_target;
void count_same_expression(SdsExpression *node)
{
  if ( same_expression(node, (SdsExpression *)same_expression_target) )
  {
    if ( !same_expression_count )
      first_same_expression = (int)node;
    ++same_expression_count;
  }
}

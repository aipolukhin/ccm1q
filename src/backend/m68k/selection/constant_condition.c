#include "expression_operands.h"

int constant_is_nonzero(int node_address);
int constant_condition(SdsExpression *node, unsigned char *truth_value)
{
  if (!expression_is_literal(node))
    return 0;
  *truth_value = constant_is_nonzero((int)node);
  return 1;
}

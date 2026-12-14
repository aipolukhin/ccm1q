#include "compiler_abi.h"
#include "expression_operands.h"
#include "record_copy.h"

SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *negate_in_place(SdsExpression *destination)
{
  SdsExpression *copy;
  SdsExpression *negated;

  copy = backend_copy_expression_node(destination);
  negated = (SdsExpression *)make_logical_not(copy);
  copy_expression_record(destination, negated);
  return destination;
}

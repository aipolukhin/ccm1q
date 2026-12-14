#include "compiler_abi.h"
#include "record_copy.h"

SdsExpression *backend_copy_expression_node(const void *);
SdsExpression *make_logical_not(SdsExpression *);
ccm1q_expression_view *negate_in_place(ccm1q_expression_view *destination)
{
  SdsExpression *copy;
  ccm1q_expression_view *negated;

  copy = backend_copy_expression_node(destination);
  negated = (ccm1q_expression_view *)make_logical_not(copy);
  copy_expression_record(destination, negated);
  return destination;
}

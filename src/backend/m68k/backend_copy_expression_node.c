/* Copy an expression without its subexpression analysis record. */
#include "compiler_abi.h"

SdsExpression **node_allocate(SdsExpression **output);
SdsExpression *backend_copy_expression_node(const void *source_node)
{
  SdsExpression *output;

  node_allocate(&output);
  ccm_copy_bytes_forward(output, source_node, sizeof(SdsExpression));
  output->subexpression_occurrence = 0;
  return output;
}

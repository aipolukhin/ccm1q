/* Copy an expression without its subexpression analysis record. */
#include "compiler_abi.h"
#include "expression_operands.h"

SdsExpression *backend_copy_expression_node(const void *source_node)
{
  SdsExpression *output;

  output = allocate_expression();
  ccm_copy_bytes_forward(output, source_node, sizeof(SdsExpression));
  output->subexpression_occurrence = 0;
  return output;
}

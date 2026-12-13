/* Copy the expression node into a fresh slot and clear its occurrence or scratch word
 * at +0x18. */
/* The copied expression clears +0x18 after copying the entire node, as the allocator does for a
 * new node. */
#include "compiler_abi.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
SdsExpression *__cdecl backend_copy_expression_node(const void *source_node);

SdsExpression *__cdecl backend_copy_expression_node(const void *source_node)
{
  SdsExpression *output;

  node_allocate(&output);
  ccm_copy_bytes_forward(output, source_node, sizeof(SdsExpression));
  output->subexpression_occurrence = 0;
  return output;
}

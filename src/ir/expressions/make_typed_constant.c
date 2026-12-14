#include "compiler_abi.h"
#include "expression_operands.h"
#include "record_copy.h"

SdsExpression **node_allocate(SdsExpression **output);
void normalize_constant(SdsExpression *node);
SdsExpression *make_typed_constant(unsigned int value, const void *source_type)
{
  SdsExpression *allocated;
  SdsExpression *node = *node_allocate(&allocated);

  node->opcode = EXPR_CONSTANT;
  node->value_or_left = value;
  copy_type_header(&node->type_header, source_type);
  normalize_constant(node);
  return allocated;
}

#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"

SdsExpression **node_allocate(SdsExpression **output);
SdsExpression *make_register_node(int register_id, const void *source_type)
{
  SdsExpression *allocated;
  SdsExpression *node = *node_allocate(&allocated);

  node->opcode = EXPR_REGISTER;
  node->value_or_left = register_id;
  copy_type_header(&node->type_header, source_type);
  return allocated;
}

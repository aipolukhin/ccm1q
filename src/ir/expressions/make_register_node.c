#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"

SdsExpression *make_register_node(int register_id, const void *source_type)
{
  SdsExpression *allocated;
  SdsExpression *node = (allocated = allocate_expression());

  node->opcode = EXPR_REGISTER;
  node->value_or_left = register_id;
  copy_type_header(&node->type_header, source_type);
  return allocated;
}

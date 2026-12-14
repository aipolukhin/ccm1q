#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *make_register_pointer_node(unsigned int register_id, SdsTypeHeader *source)
{
  SdsExpression *allocated;
  SdsExpression *node = (allocated = allocate_expression());

  node->opcode = EXPR_REGISTER;
  node->value_or_left = register_id;
  make_pointer_type(source, &node->type_header);
  return allocated;
}

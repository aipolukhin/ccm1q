#include "expression_operands.h"
#include "record_copy.h"

SdsExpression *make_register_load(void *value, int register_id)
{
  SdsTypeHeader type;
  copy_type_header(&type, value);
  SdsExpression *target = make_register_node(register_id, &type);
  return make_binary_node(EXPR_ASSIGN, target, value, &type);
}

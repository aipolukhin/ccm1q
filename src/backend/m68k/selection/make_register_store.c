#include "expression_operands.h"
#include "record_copy.h"

SdsExpression *make_register_store(void *target, int register_id)
{
  SdsTypeHeader type;
  copy_type_header(&type, target);
  SdsExpression *value = make_register_node(register_id, &type);
  return make_binary_node(EXPR_ASSIGN, target, value, &type);
}

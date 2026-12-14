#include "compiler_abi.h"
#include "m68k_selection.h"
#include "expression_operands.h"
#include "record_copy.h"
#include "compiler_operators.h"

int tmpreg(SdsInstructionRule *rule, int allow_busy_special);
SdsExpression *backend_copy_expression_node(const void *source);
void backend_materialize_expression(SdsExpression *node, int mode);
SdsExpression *make_address_of_function(int expression);
int load(SdsInstructionRule *rule, SdsExpression *node, int flags);
int store_arm_through_rule(SdsInstructionRule *rule, SdsExpression *arm)
{
  unsigned int register_id = rule->opcode_dependent_aux;
  tmpreg(rule, 0);
  SdsExpression *value = backend_copy_expression_node(arm);
  if (value->opcode == EXPR_CONSTANT)
    backend_materialize_expression(value, 0);
  value = make_address_of_function((int)value);

  unsigned int value_type[2];
  copy_type_header(value_type, &value->type_header);
  SdsExpression *destination = make_register_node(register_id, value_type);
  SdsExpression *assignment = make_binary_node(EXPR_ASSIGN, destination, value, value_type);

  arm->opcode = EXPR_INDIRECTION;
  arm->value_or_left = (unsigned int)assignment;
  arm->flags = 0;
  select_expression(assignment, 0, 16, 0, 19, 0);
  return load(rule, assignment, 0);
}

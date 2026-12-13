#include "compiler_abi.h"
#include "compiler_operators.h"

extern int __cdecl tmpreg(SdsInstructionRule *rule, int allow_busy_special);
extern SdsExpression *__cdecl backend_copy_expression_node(const void *source);
extern void __cdecl backend_materialize_expression(SdsExpression *node, int mode);
extern SdsExpression *__cdecl make_address_of_function(int expression);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl make_register_node(int register_id, unsigned int *type_words);
extern int __cdecl make_node(char opcode, int left, int right, int type_header);
extern int __cdecl crunch(SdsExpression *node, SdsInstructionRule *rule, int flags, int *context, int parent_opcode, int *parent_slot);
extern int __cdecl load(SdsInstructionRule *rule, SdsExpression *node, int flags);
int __cdecl store_arm_through_rule(SdsInstructionRule *rule, SdsExpression *arm);

int __cdecl store_arm_through_rule(SdsInstructionRule *rule, SdsExpression *arm)
{
  unsigned int register_id = rule->opcode_dependent_aux;
  tmpreg(rule, 0);
  SdsExpression *value = backend_copy_expression_node(arm);
  if (value->opcode == EXPR_CONSTANT)
    backend_materialize_expression(value, 0);
  value = make_address_of_function((int)value);

  unsigned int value_type[2];
  copy_words8(value_type, (const unsigned int *)&value->type_header);
  int destination = make_register_node(register_id, value_type);
  SdsExpression *assignment = (SdsExpression *)make_node(EXPR_ASSIGN, destination, (int)value, (int)value_type);

  arm->opcode = EXPR_INDIRECTION;
  arm->value_or_left = (unsigned int)assignment;
  arm->flags = 0;
  crunch(assignment, 0, 16, 0, 19, 0);
  return load(rule, assignment, 0);
}

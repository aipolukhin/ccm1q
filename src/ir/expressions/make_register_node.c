#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
int __cdecl make_register_node(int register_id, const SdsTypeHeader *source_type);

int __cdecl make_register_node(int register_id, const SdsTypeHeader *source_type)
{
  SdsExpression *allocated;
  SdsExpression *node = *node_allocate(&allocated);

  node->opcode = EXPR_REGISTER;
  node->value_or_left = register_id;
  node->type_header = *source_type;
  return (int)allocated;
}

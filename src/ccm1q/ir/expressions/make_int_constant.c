#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
int __cdecl make_int_constant(int value);

int __cdecl make_int_constant(int value)
{
  SdsExpression *allocated;
  SdsExpression *node = *node_allocate(&allocated);

  node->opcode = EXPR_CONSTANT;
  node->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
  node->type_header.derivation_count = 0;
  node->value_or_left = value;
  return (int)allocated;
}

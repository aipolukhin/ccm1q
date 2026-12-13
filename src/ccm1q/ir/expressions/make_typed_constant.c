#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern void __cdecl normalize_constant(SdsExpression *node);
int __cdecl make_typed_constant(int value, const SdsTypeHeader *source_type);

int __cdecl make_typed_constant(int value, const SdsTypeHeader *source_type)
{
  SdsExpression *allocated;
  SdsExpression *node = *node_allocate(&allocated);

  node->opcode = EXPR_CONSTANT;
  node->value_or_left = value;
  node->type_header = *source_type;
  normalize_constant(node);
  return (int)allocated;
}

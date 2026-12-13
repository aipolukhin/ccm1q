#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **allocated);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *node);
SdsExpression *__cdecl make_symbol_node(SdsDerivationEntry *symbol, SdsTypeHeader *source);

SdsExpression *__cdecl make_symbol_node(SdsDerivationEntry *symbol, SdsTypeHeader *source)
{
  SdsExpression *allocated;
  SdsExpression *node = *node_allocate(&allocated);

  node->opcode = EXPR_SYMBOL;
  node->value_or_left = (unsigned int)symbol;
  node->high_word_or_right = 0;
  make_pointer_type(source, &node->type_header);
  return allocated;
}

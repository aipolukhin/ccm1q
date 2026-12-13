#include "compiler_abi.h"
#include "compiler_operators.h"
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *__cdecl make_variable_node(int symbol_entry);

SdsExpression *__cdecl make_variable_node(int symbol_entry)
{
  SdsExpression *variable_node;

  node_allocate(&variable_node);
  variable_node->opcode = EXPR_VARIABLE;
  make_pointer_type(&((SdsSymbol *)symbol_entry)->type_header,
                    &variable_node->type_header);
  variable_node->value_or_left = (unsigned int)symbol_entry;
  variable_node->high_word_or_right = 0;
  return variable_node;
}

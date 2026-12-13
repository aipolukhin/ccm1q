#include "compiler_abi.h"
#include "compiler_operators.h"
extern int found_register_node;
extern int wanted_register_node_value;
void __cdecl find_register_node_callback(SdsExpression *node);

void __cdecl find_register_node_callback(SdsExpression *node)
{
  if ( node->opcode == EXPR_REGISTER && node->value_or_left == wanted_register_node_value )
    found_register_node = (int)node;
}

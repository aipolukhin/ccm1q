#include "compiler_abi.h"
#include "compiler_operators.h"

extern SdsExpression *found_register_node;
extern int wanted_register_node_value;
void find_register_node_callback(SdsExpression *node)
{
  if ( node->opcode == EXPR_REGISTER && node->register_id == (unsigned int)wanted_register_node_value )
    found_register_node = node;
}

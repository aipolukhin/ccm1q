#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int constant_is_nonzero(int);
int constant_condition(int node_address, unsigned char *truth_value)
{
  const SdsExpression *node = (const SdsExpression *)node_address;
  if ( node->opcode != EXPR_CONSTANT || (node->flags & 8) != 0 )
    return 0;
  *truth_value = constant_is_nonzero(node_address);
  return 1;
}

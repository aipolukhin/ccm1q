#include "compiler_abi.h"
#include "compiler_operators.h"

extern unsigned int register_masks[24];
extern int registers_taken;
int ccm_is_temporary_register_node(int node_address)
{
  const SdsExpression *node = (const SdsExpression *)node_address;
  return node->opcode == EXPR_REGISTER &&
         (node->value_or_left == (unsigned int)-1 ||
          (register_masks[node->value_or_left] & registers_taken) == 0);
}

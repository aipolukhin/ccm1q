#include "compiler_abi.h"

unsigned int ccm_release_register(unsigned int);
int ccm_release_node_register(int node_address)
{
  const SdsExpression *node = (const SdsExpression *)node_address;
  return ccm_release_register(node->value_or_left);
}

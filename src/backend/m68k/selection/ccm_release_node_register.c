#include "compiler_abi.h"
extern unsigned int ccm_release_register(unsigned int);
int ccm_release_node_register(int node)
{
  return ccm_release_register(*(unsigned int *)(node + 28));
}

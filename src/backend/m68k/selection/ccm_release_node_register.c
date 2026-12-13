#include "compiler_abi.h"
extern unsigned int __cdecl ccm_release_register(unsigned int);
int __cdecl ccm_release_node_register(int node);

int __cdecl ccm_release_node_register(int node)
{
  return ccm_release_register(*(unsigned int *)(node + 28));
}

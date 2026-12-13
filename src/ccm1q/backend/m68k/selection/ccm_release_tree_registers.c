#include "compiler_abi.h"
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int);
extern void __cdecl ccm_release_node_register(int, int);
void __cdecl ccm_release_tree_registers(int tree);

void __cdecl ccm_release_tree_registers(int tree)
{
  ccm_walk_temporary_register_nodes(tree, ccm_release_node_register, 0);
}

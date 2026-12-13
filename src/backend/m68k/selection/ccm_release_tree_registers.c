#include "compiler_abi.h"
extern void ccm_walk_temporary_register_nodes(int, void (*)(int, int), int);
extern void ccm_release_node_register(int, int);
void ccm_release_tree_registers(int tree)
{
  ccm_walk_temporary_register_nodes(tree, ccm_release_node_register, 0);
}

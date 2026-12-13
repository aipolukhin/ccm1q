#include "compiler_abi.h"
extern int found_register_node;
extern int wanted_register_node_value;
extern unsigned int __cdecl ccm_walk_tree_preorder(int, int (__cdecl *)(int));
extern int __cdecl find_register_node_callback(int);
int __cdecl find_register_node(int tree, int wanted_register);

int __cdecl find_register_node(int tree, int wanted_register)
{
  found_register_node = 0;
  wanted_register_node_value = wanted_register;
  ccm_walk_tree_preorder(tree, find_register_node_callback);
  return found_register_node;
}

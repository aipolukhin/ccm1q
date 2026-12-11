/* 00420a13 find_register_node (READ: the REG node of a register in a tree (the last in preorder)) */
#include "ccm1q_raw.h"
extern int found_register_node __asm__("DAT_004b74d4");
extern int wanted_register_node_value __asm__("DAT_004b74dc");
extern _DWORD __cdecl ccm_walk_tree_preorder(int, int (__cdecl *)(int)) __asm__("FUN_00420960");
extern int __cdecl find_register_node_callback(int) __asm__("FUN_00420a4b");
int __cdecl find_register_node(int tree, int wanted_register) __asm__("FUN_00420a13");

int __cdecl find_register_node(int tree, int wanted_register)
{
  found_register_node = 0;
  wanted_register_node_value = wanted_register;
  ccm_walk_tree_preorder(tree, find_register_node_callback);
  return found_register_node;
}

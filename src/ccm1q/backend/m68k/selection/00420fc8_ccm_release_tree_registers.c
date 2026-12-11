/* 00420fc8 ccm_release_tree_registers (READ: crunch spec) */
#include "ccm1q_raw.h"
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int) __asm__("FUN_00420edd");
extern void __cdecl ccm_release_node_register(int, int) __asm__("FUN_00420fe6");
void __cdecl ccm_release_tree_registers(int tree) __asm__("FUN_00420fc8");

void __cdecl ccm_release_tree_registers(int tree)
{
  ccm_walk_temporary_register_nodes(tree, ccm_release_node_register, 0);
}

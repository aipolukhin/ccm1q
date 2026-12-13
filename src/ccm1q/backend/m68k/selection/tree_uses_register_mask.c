#include "compiler_abi.h"
extern int register_mask_used;
extern int wanted_register_mask;
extern unsigned int register_masks[24];
extern int __cdecl ccm_walk_tree_preorder(int, void (__cdecl *)(int));
extern int __cdecl register_operand_in_mask_callback(int);
int __cdecl tree_uses_register_mask(int tree, int mask_register);

int __cdecl tree_uses_register_mask(int tree, int mask_register)
{
  register_mask_used = 0;
  wanted_register_mask = register_masks[mask_register];
  ccm_walk_tree_preorder(tree, (void (__cdecl *)(int))register_operand_in_mask_callback);
  return register_mask_used;
}

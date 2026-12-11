/* 00420a89 tree_uses_register_mask (READ: a flag: some node of the register-operand classes reads a REG whose mask meets the register's) */
#include "ccm1q_raw.h"
extern int register_mask_used __asm__("DAT_004b74c4");
extern int wanted_register_mask __asm__("DAT_004b74c8");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int __cdecl ccm_walk_tree_preorder(int a1, void (__cdecl *a2)(int)) __asm__("FUN_00420960");
extern int __cdecl register_operand_in_mask_callback(int) __asm__("FUN_00420ac8");
int __cdecl tree_uses_register_mask(int tree, int mask_register) __asm__("FUN_00420a89");

int __cdecl tree_uses_register_mask(int tree, int mask_register)
{
  register_mask_used = 0;
  wanted_register_mask = register_masks[mask_register];
  ccm_walk_tree_preorder(tree, (void (__cdecl *)(int))register_operand_in_mask_callback);
  return register_mask_used;
}

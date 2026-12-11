/* 00420d9e tree_has_opcode19 (READ: tree_has_opcode(tree, 19)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl tree_has_opcode(int, char) __asm__("FUN_00420cdd");
int __cdecl tree_has_opcode19(int tree) __asm__("FUN_00420d9e");

int __cdecl tree_has_opcode19(int tree)
{
  return tree_has_opcode(tree, 19);
}

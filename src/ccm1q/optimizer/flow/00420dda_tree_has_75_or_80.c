/* 00420dda tree_has_75_or_80 (READ: tree_has_either_opcode 75, 80) */
#include "ccm1q_raw.h"
extern int __cdecl tree_has_either_opcode(SdsNodeCandidate *node, char first_opcode, char second_opcode) __asm__("FUN_00420d40");
int __cdecl tree_has_75_or_80(SdsNodeCandidate *tree) __asm__("FUN_00420dda");

int __cdecl tree_has_75_or_80(SdsNodeCandidate *tree)
{
  return tree_has_either_opcode(tree, 75, 80);
}

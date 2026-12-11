/* 00420dfa contains_conditional (READ: 00420d40(tree, 96, 97): the tree has a conditional (?:) node) */
#include "ccm1q_raw.h"
extern int __cdecl tree_has_either_opcode(SdsNodeCandidate *node, char first_opcode, char second_opcode) __asm__("FUN_00420d40");
int __cdecl contains_conditional(SdsNodeCandidate *tree) __asm__("FUN_00420dfa");

int __cdecl contains_conditional(SdsNodeCandidate *tree)
{
  return tree_has_either_opcode(tree, 96, 97);
}

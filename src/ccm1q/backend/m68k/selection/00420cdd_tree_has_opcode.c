/* 00420cdd tree_has_opcode (READ: a flag: some node of the opcode in the tree) */
#include "ccm1q_raw.h"
extern char wanted_opcode __asm__("DAT_004b74c0");
extern int opcode_present __asm__("DAT_004b74bc");
extern void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");
extern void __cdecl opcode_present_callback(SdsNodeCandidate *) __asm__("FUN_00420d15");
int __cdecl tree_has_opcode(SdsNodeCandidate *node, char wanted_code) __asm__("FUN_00420cdd");

int __cdecl tree_has_opcode(SdsNodeCandidate *node, char wanted_code)
{
  wanted_opcode = wanted_code;
  opcode_present = 0;
  ccm_walk_tree_preorder(node, opcode_present_callback);
  return opcode_present;
}

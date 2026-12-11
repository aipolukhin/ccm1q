/* 00420d40 tree_has_either_opcode (READ: opcode_present_callback for one opcode, then the other) */
#include "ccm1q_raw.h"
extern char wanted_opcode __asm__("DAT_004b74c0");
extern int opcode_present __asm__("DAT_004b74bc");
extern void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");
extern void __cdecl opcode_present_callback(SdsNodeCandidate *a1) __asm__("FUN_00420d15");
int __cdecl tree_has_either_opcode(SdsNodeCandidate *node, char first_opcode, char second_opcode) __asm__("FUN_00420d40");

int __cdecl tree_has_either_opcode(SdsNodeCandidate *node, char first_opcode, char second_opcode)
{
  wanted_opcode = first_opcode;
  opcode_present = 0;
  ccm_walk_tree_preorder(node, opcode_present_callback);
  if ( !opcode_present )
  {
    wanted_opcode = second_opcode;
    ccm_walk_tree_preorder(node, opcode_present_callback);
  }
  return opcode_present;
}

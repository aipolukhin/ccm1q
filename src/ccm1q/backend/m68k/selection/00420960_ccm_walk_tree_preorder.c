/* 00420960 ccm_walk_tree_preorder (READ: crunch spec) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");

void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *))
{
  int opcode; // [esp+Ch] [ebp-4h]

  if ( node )
  {
    callback(node);
    opcode = (char)node->opcode;
    if ( (backend_opcode_class_flags[opcode] & 0x10) == 0 )
    {
      ccm_walk_tree_preorder((SdsNodeCandidate *)node->value_or_left_1c, callback);
      if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
        ccm_walk_tree_preorder((SdsNodeCandidate *)node->value_hi_or_right_20, callback);
      if ( opcode == 96 || opcode == 97 )
        ccm_walk_tree_preorder((SdsNodeCandidate *)node->flags_or_third_24, callback);
    }
  }
}

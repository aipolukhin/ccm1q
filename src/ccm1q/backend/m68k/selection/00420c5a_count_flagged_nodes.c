/* 00420c5a count_flagged_nodes (READ: the nodes with a flag bit (count, the first)) */
#include "ccm1q_raw.h"
extern int flagged_node_count __asm__("DAT_004b74d8");
extern __int16 wanted_node_flags __asm__("DAT_004b74cc");
extern int first_flagged_node __asm__("DAT_004b74d0");
extern void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");
extern void __cdecl flagged_node_callback(SdsNodeCandidate *) __asm__("FUN_00420c9e");
int __cdecl count_flagged_nodes(SdsNodeCandidate *node, __int16 node_flags) __asm__("FUN_00420c5a");

int __cdecl count_flagged_nodes(SdsNodeCandidate *node, __int16 node_flags)
{
  flagged_node_count = 0;
  wanted_node_flags = node_flags;
  first_flagged_node = 0;
  ccm_walk_tree_preorder(node, flagged_node_callback);
  return flagged_node_count;
}

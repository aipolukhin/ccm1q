/* 00420930 ccm_count_tree_nodes (READ: crunch spec) */
#include "ccm1q_raw.h"
extern int tree_node_count __asm__("DAT_004b74e0");
extern void __cdecl ccm_walk_tree_preorder(SdsNodeCandidate *node, void (__cdecl *callback)(SdsNodeCandidate *)) __asm__("FUN_00420960");
extern void __cdecl count_node_callback(SdsNodeCandidate *ignored_node) __asm__("FUN_00420a02");
int __cdecl ccm_count_tree_nodes(SdsNodeCandidate *node) __asm__("FUN_00420930");

int __cdecl ccm_count_tree_nodes(SdsNodeCandidate *node)
{
  tree_node_count = 0;
  ccm_walk_tree_preorder(node, count_node_callback);
  return tree_node_count;
}

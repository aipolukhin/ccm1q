/* 00420a02 count_node_callback (READ: ccm_count_tree_nodes: one more node) */
#include "ccm1q_raw.h"
extern int tree_node_count __asm__("DAT_004b74e0");
void __cdecl count_node_callback(SdsNodeCandidate *ignored_node) __asm__("FUN_00420a02");

void __cdecl count_node_callback(SdsNodeCandidate *ignored_node)
{
  ++tree_node_count;
}

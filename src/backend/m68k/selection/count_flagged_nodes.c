#include "compiler_abi.h"
extern int flagged_node_count;
extern short wanted_node_flags;
extern int first_flagged_node;
extern void __cdecl ccm_walk_tree_preorder(SdsExpression *node, void (__cdecl *callback)(SdsExpression *));
extern void __cdecl flagged_node_callback(SdsExpression *);
int __cdecl count_flagged_nodes(SdsExpression *node, short node_flags);

int __cdecl count_flagged_nodes(SdsExpression *node, short node_flags)
{
  flagged_node_count = 0;
  wanted_node_flags = node_flags;
  first_flagged_node = 0;
  ccm_walk_tree_preorder(node, flagged_node_callback);
  return flagged_node_count;
}

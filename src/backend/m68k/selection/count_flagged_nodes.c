#include "compiler_abi.h"
extern int flagged_node_count;
extern short wanted_node_flags;
extern int first_flagged_node;
extern void ccm_walk_tree_preorder(SdsExpression *node, void (*callback)(SdsExpression *));
extern void flagged_node_callback(SdsExpression *);
int count_flagged_nodes(SdsExpression *node, short node_flags)
{
  flagged_node_count = 0;
  wanted_node_flags = node_flags;
  first_flagged_node = 0;
  ccm_walk_tree_preorder(node, flagged_node_callback);
  return flagged_node_count;
}

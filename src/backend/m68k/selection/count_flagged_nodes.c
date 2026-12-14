#include "compiler_abi.h"
#include "expression_operands.h"

extern int flagged_node_count;
extern short wanted_node_flags;
extern int first_flagged_node;
void flagged_node_callback(SdsExpression *);
int count_flagged_nodes(SdsExpression *node, short node_flags)
{
  flagged_node_count = 0;
  wanted_node_flags = node_flags;
  first_flagged_node = 0;
  ccm_walk_tree_preorder(node, flagged_node_callback);
  return flagged_node_count;
}

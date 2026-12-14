#include "compiler_abi.h"
#include "expression_operands.h"

extern int tree_node_count;
void count_node_callback(SdsExpression *ignored_node);
int ccm_count_tree_nodes(SdsExpression *node)
{
  tree_node_count = 0;
  ccm_walk_tree_preorder(node, count_node_callback);
  return tree_node_count;
}

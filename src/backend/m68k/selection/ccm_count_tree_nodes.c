#include "compiler_abi.h"
extern int tree_node_count;
extern void ccm_walk_tree_preorder(SdsExpression *node, void (*callback)(SdsExpression *));
extern void count_node_callback(SdsExpression *ignored_node);
int ccm_count_tree_nodes(SdsExpression *node)
{
  tree_node_count = 0;
  ccm_walk_tree_preorder(node, count_node_callback);
  return tree_node_count;
}

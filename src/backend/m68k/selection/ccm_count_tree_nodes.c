#include "compiler_abi.h"
extern int tree_node_count;
extern void __cdecl ccm_walk_tree_preorder(SdsExpression *node, void (__cdecl *callback)(SdsExpression *));
extern void __cdecl count_node_callback(SdsExpression *ignored_node);
int __cdecl ccm_count_tree_nodes(SdsExpression *node);

int __cdecl ccm_count_tree_nodes(SdsExpression *node)
{
  tree_node_count = 0;
  ccm_walk_tree_preorder(node, count_node_callback);
  return tree_node_count;
}

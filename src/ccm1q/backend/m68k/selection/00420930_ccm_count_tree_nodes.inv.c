/* Inverse of ccm_count_tree_nodes (00420930), from its code: tree_node_count reset, one
   count_node_callback per node the preorder walker visits.  So the value is the number of
   nodes: the trees of that many nodes (each such preorder by inv_ccm_walk_tree_preorder),
   the count left at it. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_count_tree_nodes(int count)
{
  return count >= 0 ? count : -1;
}

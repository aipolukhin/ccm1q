#include "m68k_selection.h"

void ccm_release_tree_registers(SdsExpression *tree)
{
  ccm_walk_temporary_register_nodes(tree, ccm_release_node_register, 0);
}

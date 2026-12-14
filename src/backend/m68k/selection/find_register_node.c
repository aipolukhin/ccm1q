#include "compiler_abi.h"
#include "m68k_selection.h"
#include "expression_operands.h"

extern SdsExpression *found_register_node;
extern int wanted_register_node_value;
void find_register_node_callback(SdsExpression *node);
SdsExpression *find_register_node(SdsExpression *tree, int wanted_register)
{
  found_register_node = 0;
  wanted_register_node_value = wanted_register;
  ccm_walk_tree_preorder(tree, find_register_node_callback);
  return found_register_node;
}

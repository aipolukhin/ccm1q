#include "compiler_abi.h"

extern int tree_node_count;
void count_node_callback(SdsExpression *ignored_node)
{
  ++tree_node_count;
}

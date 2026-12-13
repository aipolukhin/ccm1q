#include "compiler_abi.h"
extern int tree_node_count;
void __cdecl count_node_callback(SdsExpression *ignored_node);

void __cdecl count_node_callback(SdsExpression *ignored_node)
{
  ++tree_node_count;
}

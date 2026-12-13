#include "compiler_abi.h"
extern int first_flagged_node;
extern int flagged_node_count;
extern short wanted_node_flags;
void __cdecl flagged_node_callback(SdsExpression *node);

void __cdecl flagged_node_callback(SdsExpression *node)
{
  if ( (node->flags & (unsigned short)wanted_node_flags) != 0 )
  {
    if ( !flagged_node_count )
      first_flagged_node = (int)node;
    ++flagged_node_count;
  }
}

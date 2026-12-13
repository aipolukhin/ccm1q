#include "compiler_abi.h"
void __cdecl copy_first_child_links(unsigned int *node);

void __cdecl copy_first_child_links(unsigned int *node)
{
  while ( node )
  {
    node[3] = node[1];
    copy_first_child_links((unsigned int *)node[1]);
    node = (unsigned int *)node[2];
  }
}

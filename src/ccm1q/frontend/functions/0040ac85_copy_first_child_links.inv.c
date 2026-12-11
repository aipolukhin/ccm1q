/* Inverse of copy_first_child_links (0040ac85), from its code: along a sibling list (+8)
   each node's +0xc set to its first child (+4), the child's list done the same way
   (recursively).  So the +0xc words before are lost (any); now every node of the tree
   has +0xc its +4 (inv_copy_first_child_links_holds, walked with an explicit stack of the
   siblings left: 1 when so, 0 not, -1 past the stack). */
#include "ccm1q_raw.h"
#include "inverse.h"
#define STACK 65536
static const unsigned int *stack[STACK];
int inv_copy_first_child_links_holds(const unsigned int *node)
{
  int depth = 0;
  for ( ;; )
  {
    if ( node )
    {
      if ( node[3] != node[1] )
        return 0;
      if ( depth == STACK )
        return -1;
      stack[depth++] = (const unsigned int *)node[2];
      node = (const unsigned int *)node[1];
    }
    else if ( depth )
      node = stack[--depth];
    else
      return 1;
  }
}

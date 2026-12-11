/* 0040ac85 copy_first_child_links (READ: over the tree (first child +4, next sibling +8) each node's +0xc set to its +4) */
#include "ccm1q_raw.h"
void __cdecl copy_first_child_links(_DWORD *node) __asm__("FUN_0040ac85");

void __cdecl copy_first_child_links(_DWORD *node)
{
  while ( node )
  {
    node[3] = node[1];
    copy_first_child_links((_DWORD *)node[1]);
    node = (_DWORD *)node[2];
  }
}

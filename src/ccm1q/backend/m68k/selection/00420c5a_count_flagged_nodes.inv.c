/* Inverse of count_flagged_nodes (00420c5a), from its code: the count and first node
   reset, the flag bits stored, the walk counting the nodes with any of them (the first
   kept).  So for the tree, the count and the first node: the flag masks giving them are
   those missing every node before the first (*forbidden), meeting the first's flags
   (*first_flags), and meeting exactly count - 1 of the later nodes' flags (later[], their
   number): the preorder by the walk. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void __cdecl walk_tree_flags(InvNode *node, void (__cdecl *callback)(InvNode *)) __asm__("FUN_00420960");
static const InvNode *first_node;
static int seen_first, later_count, later_max;
static unsigned short *later_flags, forbidden_flags;

static void __cdecl collect_flags(InvNode *node)
{
  if ( node == first_node && !seen_first )
    seen_first = 1;
  else if ( !seen_first )
    forbidden_flags |= node->flags_08;
  else if ( later_count < later_max )
    later_flags[later_count++] = node->flags_08;
}

int inv_count_flagged_nodes(InvNode *tree, int count, const InvNode *first, unsigned short *forbidden, unsigned short *first_flags,
                            unsigned short *later, int max)
{
  first_node = first, seen_first = 0, later_count = 0, later_max = max, later_flags = later, forbidden_flags = 0;
  if ( !count )
  {
    first_node = 0, seen_first = 0;
    walk_tree_flags(tree, collect_flags);   /* (every node before none: all forbidden) */
    *forbidden = forbidden_flags, *first_flags = 0;
    return first ? -1 : 0;
  }
  walk_tree_flags(tree, collect_flags);
  if ( !seen_first )
    return -1;
  *forbidden = forbidden_flags, *first_flags = first->flags_08;
  return later_count;
}

int inv_count_flagged_nodes_holds(unsigned short mask, int count, unsigned short forbidden, unsigned short first_flags, const unsigned short *later, int n)
{
  int k, hits = 0;
  if ( !count )
    return !(mask & forbidden);
  if ( (mask & forbidden) || !(mask & first_flags) )
    return 0;
  for ( k = 0; k < n; ++k )
    hits += (later[k] & mask) != 0;
  return hits == count - 1;
}

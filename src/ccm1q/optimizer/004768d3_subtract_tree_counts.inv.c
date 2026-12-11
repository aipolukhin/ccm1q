/* Inverse of subtract_tree_counts (004768d3), from its code: over the tree (by the opcode's
   class flags DAT_004bd5a0: 0x10 a leaf, 0x20 the left operand, 0x40 both) each node with a
   record (+0x18) has the count at its record's +8's +8 lowered by the amount.  So a count
   before is the count now plus the amount times the nodes leading to it: the tree walked
   with an explicit stack, the counts' addresses kept in a search tree (tsearch) with
   their visits; inv_subtract_tree_counts gives each count's address and value before
   (*counts, at most max; the number of them, -1 past the stack or max). */
#include "ccm1q_raw.h"
#include "inverse.h"
#include "subexpression_analysis.h"

extern void __cdecl subtract_tree_counts(SdsNodeCandidate *tree, int decrement) __asm__("FUN_004768d3");
extern char opcode_class_flags_counts[98] __asm__("DAT_004bd5a0");
#define STACK 65536
static const InvNode *stack[STACK];
static InvCountBefore *found;
static int found_count, found_max;
static int by_address(const void *a, const void *b)
{
  unsigned int x = (unsigned int)((const InvCountBefore *)a)->address;
  unsigned int y = (unsigned int)((const InvCountBefore *)b)->address;
  return x < y ? -1 : x > y;
}
static void no_free(void *node)
{
  (void)node;
}
/* O(n log n) time and O(n) space for n visited nodes. */
int inv_subtract_tree_counts(const InvNode *tree, int amount, InvCountBefore *counts, int max)
{
  void *root = 0;
  int depth = 0, result;
  found = counts, found_count = 0, found_max = max;
  if ( tree )
    stack[depth++] = tree;
  while ( depth )
  {
    const InvNode *node = stack[--depth];
    int flags;
    if ( !node )
      continue;
    flags = opcode_class_flags_counts[(signed char)node->opcode_0a];
    if ( node->unknown_18 )
    {
      const SdsSubexpressionOccurrence *occurrence = (const SdsSubexpressionOccurrence *)node->unknown_18;
      InvCountBefore key, **at;
      key.address = &occurrence->candidate->occurrence_count;
      if ( !(at = (InvCountBefore **)tfind(&key, &root, by_address)) )
      {
        if ( found_count == found_max )
          return tdestroy(root, no_free), -1;
        counts[found_count] = key, counts[found_count].visits = 0;
        if ( !(at = (InvCountBefore **)tsearch(&counts[found_count++], &root, by_address)) )
          return tdestroy(root, no_free), -1;
      }
      ++(*at)->visits;
    }
    if ( flags & 0x10 )
      continue;
    if ( depth + 2 > STACK )
      return tdestroy(root, no_free), -1;
    if ( flags & 0x20 )
      stack[depth++] = (const InvNode *)node->left_1c;
    else if ( flags & 0x40 )
      stack[depth++] = (const InvNode *)node->right_20, stack[depth++] = (const InvNode *)node->left_1c;
  }
  tdestroy(root, no_free);
  for ( result = 0; result < found_count; ++result )
    counts[result].before = (int)(*counts[result].address + (unsigned int)amount * (unsigned int)counts[result].visits);
  return found_count;
}

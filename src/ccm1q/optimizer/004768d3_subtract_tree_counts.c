/* 004768d3. Discount each subexpression occurrence in the supplied tree. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern void __cdecl subtract_tree_counts(SdsNodeCandidate *tree, int decrement) __asm__("FUN_004768d3");

extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");

void __cdecl subtract_tree_counts(SdsNodeCandidate *tree, int decrement)
{
  if (!tree)
    return;
  SdsSubexpressionOccurrence *occurrence = node_subexpression_occurrence(tree);
  if (occurrence)
    occurrence->candidate->occurrence_count -= (unsigned int)decrement;
  int flags = backend_opcode_class_flags[(signed char)tree->opcode];
  if (flags & 0x10)
    return;
  if (flags & 0x20)
  {
    subtract_tree_counts((SdsNodeCandidate *)tree->value_or_left_1c, decrement);
  }
  else if (flags & 0x40)
  {
    subtract_tree_counts((SdsNodeCandidate *)tree->value_or_left_1c, decrement);
    subtract_tree_counts((SdsNodeCandidate *)tree->value_hi_or_right_20, decrement);
  }
}

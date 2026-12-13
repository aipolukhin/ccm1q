/* Discount each subexpression occurrence in the supplied tree. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern void __cdecl subtract_tree_counts(SdsExpression *tree, int decrement);

extern char backend_opcode_class_flags[98];

void __cdecl subtract_tree_counts(SdsExpression *tree, int decrement)
{
  if (!tree)
    return;
  SdsSubexpressionOccurrence *occurrence = tree->subexpression_occurrence;
  if (occurrence)
    occurrence->candidate->occurrence_count -= (unsigned int)decrement;
  int flags = backend_opcode_class_flags[(signed char)tree->opcode];
  if (flags & 0x10)
    return;
  if (flags & 0x20)
  {
    subtract_tree_counts((SdsExpression *)tree->value_or_left, decrement);
  }
  else if (flags & 0x40)
  {
    subtract_tree_counts((SdsExpression *)tree->value_or_left, decrement);
    subtract_tree_counts((SdsExpression *)tree->high_word_or_right, decrement);
  }
}

/* 00476802. Mark subexpressions whose repeated evaluation costs more than a temporary. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_head __asm__("DAT_004b9908");
extern int subexpression_low_cost __asm__("DAT_004ae168");
extern int subexpression_high_cost __asm__("DAT_004ae16c");
extern int subexpression_cost_threshold __asm__("DAT_004ae170");
extern int __cdecl promote_costly_objects(void) __asm__("FUN_00476802");
extern void __cdecl subtract_tree_counts(SdsNodeCandidate *tree, int decrement) __asm__("FUN_004768d3");

int __cdecl promote_costly_objects(void)
{
  for (SdsSubexpressionCandidate *candidate = subexpression_head; candidate; candidate = candidate->next)
  {
    unsigned int count = candidate->occurrence_count;
    if (ccm_subexpression_profitable(count, candidate->weight,
                                      subexpression_cost_threshold, subexpression_low_cost, subexpression_high_cost))
    {
      candidate->promote = 1;
      subtract_tree_counts(candidate->first_occurrence->expression, (int)(count - 1u));
    }
  }
  return 0;
}

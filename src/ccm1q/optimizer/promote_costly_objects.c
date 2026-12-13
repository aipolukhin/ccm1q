/* Mark subexpressions whose repeated evaluation costs more than a temporary. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSubexpression *subexpression_head;
extern int subexpression_low_cost;
extern int subexpression_high_cost;
extern int subexpression_cost_threshold;
extern int __cdecl promote_costly_objects(void);
extern void __cdecl subtract_tree_counts(SdsExpression *tree, int decrement);

int __cdecl promote_costly_objects(void)
{
  for (SdsSubexpression *candidate = subexpression_head; candidate; candidate = candidate->next)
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

/* Scan expressions and invalidate candidates at each block item. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSourceStatement *subexpression_item;
int scan_exp(SdsExpression *expression);

int item_tree(int item_address);
int contains_conditional(SdsExpression *expression);
int single_use_reference(const SdsSourceStatement *item);
int *mark_objects_of_item(const SdsSourceStatement *item);
int scan_block_subexpressions(const SdsSourceFlowBlock *block)
{
  for (SdsSourceStatement *item = block->first_statement; item; item = item->next)
  {
    subexpression_item = item;
    SdsExpression *expression = (SdsExpression *)item_tree((int)item);
    if (single_use_reference(item) && !contains_conditional(expression))
      scan_exp(expression);
    mark_objects_of_item(item);
  }
  return 0;
}

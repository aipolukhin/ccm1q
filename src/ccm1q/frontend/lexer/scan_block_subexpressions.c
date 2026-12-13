/* Scan expressions and invalidate candidates at each block item. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"

extern SdsSourceStatement *subexpression_item;
extern int __cdecl scan_exp(SdsExpression *expression);

extern int __cdecl item_tree(int item_address);
extern int __cdecl contains_conditional(SdsExpression *expression);
extern int __cdecl single_use_reference(const SdsSourceStatement *item);
extern int *__cdecl mark_objects_of_item(const SdsSourceStatement *item);
int __cdecl scan_block_subexpressions(const SdsSourceFlowBlock *block);

int __cdecl scan_block_subexpressions(const SdsSourceFlowBlock *block)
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

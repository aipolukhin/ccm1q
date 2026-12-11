/* 00475d84. Scan expressions and invalidate candidates at each block item. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSourceStatementCandidate *subexpression_item __asm__("DAT_004b9900");
extern int __cdecl scan_exp(SdsNodeCandidate *expression) __asm__("FUN_00475e0f");

extern int __cdecl item_tree(int item_address) __asm__("FUN_004452d4");
extern int __cdecl contains_conditional(SdsNodeCandidate *expression) __asm__("FUN_00420dfa");
extern BOOL __cdecl single_use_reference(const SdsSourceStatementCandidate *item) __asm__("FUN_004764f6");
extern int *__cdecl mark_objects_of_item(const SdsSourceStatementCandidate *item) __asm__("FUN_0047660c");
int __cdecl scan_block_subexpressions(const SdsSourceFlowBlockCandidate *block) __asm__("FUN_00475d84");

int __cdecl scan_block_subexpressions(const SdsSourceFlowBlockCandidate *block)
{
  for (SdsSourceStatementCandidate *item = block->statement_head_18; item; item = item->next_04)
  {
    subexpression_item = item;
    SdsNodeCandidate *expression = (SdsNodeCandidate *)item_tree((int)item);
    if (single_use_reference(item) && !contains_conditional(expression))
      scan_exp(expression);
    mark_objects_of_item(item);
  }
  return 0;
}

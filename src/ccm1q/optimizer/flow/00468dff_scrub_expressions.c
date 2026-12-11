/* 00468dff. Fold address increments into neighbouring expressions. */
#include "ccm1q_raw.h"
#include "address_increments.h"

extern char opt_67 __asm__("DAT_004be6a7");
extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset) __asm__("FUN_00468dc0");
extern SdsSourceScopeOwnerCandidate *__cdecl indexed_address_scale(SdsNodeCandidate *expression, bool *nonnegative, int *step_out) __asm__("FUN_00468f2d");
extern int __cdecl absorb_increment(SdsCompilerBlockCandidate *block, SdsSourceStatementCandidate *item, SdsSourceScopeOwnerCandidate *owner,
                                    int step, int backward, SdsNodeCandidate *step_tree) __asm__("FUN_0046922f");
extern int __cdecl lv_repair_block(int block) __asm__("FUN_00456e6c");
int __cdecl scrub_expressions(SdsCompilerBlockCandidate *first_block) __asm__("FUN_00468dff");

int __cdecl scrub_expressions(SdsCompilerBlockCandidate *first_block)
{
  int any_absorbed = 0;
  if (!opt_67)
    return 0;

  reset_counter_once(0);
  for (SdsCompilerBlockCandidate *block = first_block; block; block = block->next)
  {
    int absorbed = 0;
    for (SdsCompilerActionCandidate *action = block->action_list_10; action; action = action->next)
    {
      if (action->kind_15 != 1)
        continue;
      SdsNodeCandidate *tree = (SdsNodeCandidate *)action->polymorphic_payload_18;
      bool nonnegative;
      int step;
      SdsSourceScopeOwnerCandidate *owner = indexed_address_scale(tree, &nonnegative, &step);
      if (owner)
        absorbed |= absorb_increment(block, (SdsSourceStatementCandidate *)action->polymorphic_0c,
                                     owner, step, nonnegative, tree);
    }
    if (absorbed)
    {
      lv_repair_block((int)block);
      any_absorbed = 1;
    }
  }
  return any_absorbed;
}

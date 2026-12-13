/* Fold address increments into neighbouring expressions. */
#include "compiler_abi.h"
#include "options_file.h"
#include "address_increments.h"
#include "ir_action_codes.h"

extern SdsPendingAddressIncrement *__cdecl reset_counter_once(int reset);
extern SdsSourceScopeOwner *__cdecl indexed_address_scale(SdsExpression *expression, bool *nonnegative, int *step_out);
extern int __cdecl absorb_increment(SdsBasicBlock *block, SdsSourceStatement *item, SdsSourceScopeOwner *owner,
                                    int step, int backward, SdsExpression *step_tree);
extern int __cdecl lv_repair_block(int block);
int __cdecl scrub_expressions(SdsBasicBlock *first_block);

int __cdecl scrub_expressions(SdsBasicBlock *first_block)
{
  int any_absorbed = 0;
  if (!compiler_options.optimize_expressions)
    return 0;

  reset_counter_once(0);
  for (SdsBasicBlock *block = first_block; block; block = block->next)
  {
    int absorbed = 0;
    for (SdsAction *action = block->first_action; action; action = action->next)
    {
      if (action->kind != SDS_ACTION_EXPRESSION)
        continue;
      SdsExpression *tree = (SdsExpression *)action->payload;
      bool nonnegative;
      int step;
      SdsSourceScopeOwner *owner = indexed_address_scale(tree, &nonnegative, &step);
      if (owner)
        absorbed |= absorb_increment(block, action->source_statement,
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

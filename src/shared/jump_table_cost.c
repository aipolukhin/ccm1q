#include "compiler_abi.h"
#include "switch_strategy.h"

void jump_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchNarrowing *plan)
{
  const SdsSwitchCostRow *cost;

  *space = 0;
  *time = 0;
  choose_narrow_shift(block, time, space, &cost, 0, plan);
  *space += cost->linear_setup_space + cases->case_count * cost->key.space;
  unsigned int result = (cases->case_count * cost->key.time) >> 1;
  *time += result;
}

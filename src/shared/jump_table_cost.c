#include "compiler_abi.h"
#include "switch_cost.h"

unsigned int jump_table_cost(int table, int operand, unsigned int *space, unsigned int *time, int *plan)
{
  const SdsSourceBranchTable *cases = (const SdsSourceBranchTable *)table;
  const SdsSwitchCostRow *cost;

  *space = 0;
  *time = 0;
  choose_narrow_shift((SdsSourceFlowBlock *)operand, time, space, &cost, 0, (SdsSwitchNarrowing *)plan);
  *space += cost->linear_setup_space + cases->case_count * cost->key.space;
  unsigned int result = (cases->case_count * cost->key.time) >> 1;
  *time += result;
  return result;
}

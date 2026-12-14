#include "compiler_abi.h"
#include "switch_strategy.h"

void range_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchOffset *plan)
{
  const SdsSwitchCostRow *cost;

  *space = 0;
  *time = 0;
  if (!cases->sorted_case_count)
    return;

  unsigned int unsigned_span = cases->sorted_maximum - cases->sorted_minimum;
  unsigned int signed_span = (unsigned int)cases->sorted_signed_maximum - cases->sorted_signed_minimum;
  int shift = choose_offset_shift(block, time, space, &cost,
                                  signed_span < unsigned_span, 1, plan);
  unsigned_span >>= shift;
  signed_span >>= shift;
  unsigned int entries = (signed_span < unsigned_span ? signed_span : unsigned_span) + 1;
  if (entries >= 0x4000) {
    *space = -1;
    *time = -1;
    return;
  }
  *time += cost->direct_setup.time;
  unsigned int result = cost->direct_setup.space + entries * cost->direct_entry_space;
  *space += result;
}

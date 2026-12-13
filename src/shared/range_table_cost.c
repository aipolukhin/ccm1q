#include "compiler_abi.h"
#include "switch_cost.h"

int range_table_cost(unsigned int *table, int operand, unsigned int *space, unsigned int *time, int plan)
{
  const SdsSourceBranchTable *cases = (const SdsSourceBranchTable *)table;
  const SdsSwitchCostRow *cost;

  *space = 0;
  *time = 0;
  if (!cases->sorted_case_count)
    return (int)time;

  unsigned int unsigned_span = cases->sorted_maximum - cases->sorted_minimum;
  unsigned int signed_span = (unsigned int)cases->sorted_signed_maximum - cases->sorted_signed_minimum;
  int shift = choose_offset_shift((SdsSourceFlowBlock *)operand, time, space, &cost,
                                  signed_span < unsigned_span, 1, (SdsSwitchOffset *)plan);
  unsigned_span >>= shift;
  signed_span >>= shift;
  unsigned int entries = (signed_span < unsigned_span ? signed_span : unsigned_span) + 1;
  if (entries >= 0x4000) {
    *space = -1;
    *time = -1;
    return (int)time;
  }
  *time += cost->direct_setup.time;
  unsigned int result = cost->direct_setup.space + entries * cost->direct_entry_space;
  *space += result;
  return (int)result;
}

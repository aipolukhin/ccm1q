#include "compiler_abi.h"
#include "host_scalar_types.h"
#include "switch_strategy.h"

extern const SdsSwitchCostRow shift_cost_rows[];
extern int function_alignment;

void offset_table_cost(const SdsSourceBranchTable *cases, SdsSourceFlowBlock *block,
                     unsigned int *space, unsigned int *time, SdsSwitchOffset *plan)
{
  unsigned int entries = cases->sorted_case_count;
  const SdsSwitchCostRow *cost;

  *space = 0;
  *time = 0;
  if (!entries)
    return;

  unsigned int unsigned_span = cases->sorted_maximum - cases->sorted_minimum;
  unsigned int signed_span = (unsigned int)cases->sorted_signed_maximum - cases->sorted_signed_minimum;
  choose_offset_shift(block, time, space, &cost,
                      signed_span < unsigned_span, 0, plan);

  int entry_bytes = fits_unsigned(plan->span, 8) ? 1 : fits_unsigned(plan->span, 16) ? 2 : 4;
  cost = &shift_cost_rows[entry_bytes / 2];
  if (entries >= 0x4000 || cost->offset_pair_time == 255) {
    *space = -1;
    *time = -1;
    return;
  }

  *time += cost->offset_setup.time + (entries >> 1) * cost->offset_pair_time;
  int byte_padding = entry_bytes == 1 && function_alignment != 1;
  unsigned int result = cost->offset_setup.space + entries * cost->offset_entry_space
                      + entry_bytes * (entries + byte_padding) / function_alignment;
  *space += result;
}

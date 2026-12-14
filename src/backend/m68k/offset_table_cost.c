#include "compiler_abi.h"
#include "host_scalar_types.h"
#include "switch_cost.h"

extern const SdsSwitchCostRow shift_cost_rows[];
extern int function_alignment;

unsigned int offset_table_cost(unsigned int *table, int operand, unsigned int *space,
                               unsigned int *time, int plan)
{
  const SdsSourceBranchTable *cases = (const SdsSourceBranchTable *)table;
  unsigned int entries = cases->sorted_case_count;
  const SdsSwitchCostRow *cost;
  SdsSwitchOffset *offset = (SdsSwitchOffset *)plan;

  *space = 0;
  *time = 0;
  if (!entries)
    return (unsigned int)time;

  unsigned int unsigned_span = cases->sorted_maximum - cases->sorted_minimum;
  unsigned int signed_span = (unsigned int)cases->sorted_signed_maximum - cases->sorted_signed_minimum;
  choose_offset_shift((SdsSourceFlowBlock *)operand, time, space, &cost,
                      signed_span < unsigned_span, 0, offset);

  int entry_bytes = fits_unsigned(offset->span, 8) ? 1 : fits_unsigned(offset->span, 16) ? 2 : 4;
  cost = &shift_cost_rows[entry_bytes / 2];
  if (entries >= 0x4000 || cost->offset_pair_time == 255) {
    *space = -1;
    *time = -1;
    return (unsigned int)time;
  }

  *time += cost->offset_setup.time + (entries >> 1) * cost->offset_pair_time;
  int byte_padding = entry_bytes == 1 && function_alignment != 1;
  unsigned int result = cost->offset_setup.space + entries * cost->offset_entry_space
                      + entry_bytes * (entries + byte_padding) / function_alignment;
  *space += result;
  return result;
}

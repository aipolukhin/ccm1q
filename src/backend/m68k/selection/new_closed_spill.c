#include "compiler_abi.h"
extern SdsSpillBookkeeping **allocate_spill_record(SdsSpillBookkeeping **output);
extern SdsSpillBookkeeping *spill_list_push(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);
extern SdsSpillBookkeeping *spill_closed_records;
SdsSpillBookkeeping *new_closed_spill(int stack_offset, int stack_delta)
{
  SdsSpillBookkeeping *output;
  SdsSpillBookkeeping *spill_record;

  allocate_spill_record(&output);
  spill_record = output;
  output->position_before = 0;
  spill_record->position_after = 0;
  spill_record->stack_offset = stack_offset;
  spill_record->stack_delta = stack_delta;
  spill_list_push(output, &spill_closed_records);
  return output;
}

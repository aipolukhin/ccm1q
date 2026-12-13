#include "compiler_abi.h"
extern SdsSpillBookkeeping **__cdecl allocate_spill_record(SdsSpillBookkeeping **output);
extern SdsSpillBookkeeping *__cdecl spill_list_push(SdsSpillBookkeeping *record, SdsSpillBookkeeping **head);
extern SdsSpillBookkeeping *spill_open_records;
SdsSpillBookkeeping *__cdecl new_open_spill();

SdsSpillBookkeeping *__cdecl new_open_spill()
{
  SdsSpillBookkeeping *output;
  SdsSpillBookkeeping *spill_record;

  allocate_spill_record(&output);
  spill_record = output;
  output->position_before = 0;
  spill_record->position_after = 0;
  spill_record->stack_offset = 0;
  spill_record->stack_delta = 0;
  spill_list_push(output, &spill_open_records);
  return output;
}

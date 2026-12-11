/* 004814bb new_closed_spill (READ: a spill record with a stack offset and delta pushed on the closed list) */
#include "ccm1q_raw.h"
extern SdsSpillBookkeepingCandidate **__cdecl allocate_spill_record(SdsSpillBookkeepingCandidate **output) __asm__("FUN_00429bb1");
extern SdsSpillBookkeepingCandidate *__cdecl spill_list_push(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_0048151a");
extern SdsSpillBookkeepingCandidate *spill_closed_records __asm__("DAT_004b9d20");
SdsSpillBookkeepingCandidate *__cdecl new_closed_spill(int stack_offset, int stack_delta) __asm__("FUN_004814bb");

SdsSpillBookkeepingCandidate *__cdecl new_closed_spill(int stack_offset, int stack_delta)
{
  SdsSpillBookkeepingCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsSpillBookkeepingCandidate *spill_record; // [esp+10h] [ebp-4h]

  allocate_spill_record(&output);
  spill_record = output;
  output->before_position_08 = 0;
  spill_record->after_position_0c = 0;
  spill_record->stack_offset_10 = stack_offset;
  spill_record->stack_delta_14 = stack_delta;
  spill_list_push(output, &spill_closed_records);
  return output;
}

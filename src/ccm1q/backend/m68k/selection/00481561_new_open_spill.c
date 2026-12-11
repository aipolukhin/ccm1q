/* 00481561 new_open_spill (READ: an empty spill record pushed on the open list) */
#include "ccm1q_raw.h"
extern SdsSpillBookkeepingCandidate **__cdecl allocate_spill_record(SdsSpillBookkeepingCandidate **output) __asm__("FUN_00429bb1");
extern SdsSpillBookkeepingCandidate *__cdecl spill_list_push(SdsSpillBookkeepingCandidate *record, SdsSpillBookkeepingCandidate **head) __asm__("FUN_0048151a");
extern SdsSpillBookkeepingCandidate *spill_open_records __asm__("DAT_004b9d38");
SdsSpillBookkeepingCandidate *__cdecl new_open_spill() __asm__("FUN_00481561");

SdsSpillBookkeepingCandidate *__cdecl new_open_spill()
{
  SdsSpillBookkeepingCandidate *output; // [esp+Ch] [ebp-8h] BYREF
  SdsSpillBookkeepingCandidate *spill_record; // [esp+10h] [ebp-4h]

  allocate_spill_record(&output);
  spill_record = output;
  output->before_position_08 = 0;
  spill_record->after_position_0c = 0;
  spill_record->stack_offset_10 = 0;
  spill_record->stack_delta_14 = 0;
  spill_list_push(output, &spill_open_records);
  return output;
}

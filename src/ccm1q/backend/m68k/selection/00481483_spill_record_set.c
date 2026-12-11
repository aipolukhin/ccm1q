/* 00481483 spill_record_set (READ: stores positions, stack offset and delta into a spill record) */
#include "ccm1q_raw.h"
int __cdecl spill_record_set(SdsSpillBookkeepingCandidate *record, int before_position, int after_position, int stack_offset, int stack_delta) __asm__("FUN_00481483");

int __cdecl spill_record_set(
        SdsSpillBookkeepingCandidate *record,
        int before_position,
        int after_position,
        int stack_offset,
        int stack_delta)
{
  record->before_position_08 = before_position;
  record->after_position_0c = after_position;
  record->stack_offset_10 = stack_offset;
  record->stack_delta_14 = stack_delta;
  return stack_delta;
}

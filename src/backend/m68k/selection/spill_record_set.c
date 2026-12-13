#include "compiler_abi.h"
int __cdecl spill_record_set(SdsSpillBookkeeping *record, int before_position, int after_position, int stack_offset, int stack_delta);

int __cdecl spill_record_set(
        SdsSpillBookkeeping *record,
        int before_position,
        int after_position,
        int stack_offset,
        int stack_delta)
{
  record->position_before = before_position;
  record->position_after = after_position;
  record->stack_offset = stack_offset;
  record->stack_delta = stack_delta;
  return stack_delta;
}

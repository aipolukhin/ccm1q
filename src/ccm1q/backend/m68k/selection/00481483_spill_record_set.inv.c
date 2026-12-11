/* Inverse of spill_record_set (00481483), from its code: the two positions, the stack
   offset and delta stored in the record (their earlier values overwritten), the delta its
   value.  So the record gives them back. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_spill_record_set(const InvSpillRecord *record, int *before_position, int *after_position, int *stack_offset, int *stack_delta)
{
  *before_position = record->before_position, *after_position = record->after_position;
  *stack_offset = record->stack_offset, *stack_delta = record->stack_delta;
  return record->stack_delta;
}

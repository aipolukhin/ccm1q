/* Inverse of new_closed_spill (004814bb), from its code: a spill record allocated with
   positions 0, the stack offset and delta, pushed on the closed records.  So the closed
   list's head (popped: inv_spill_list_push) gives the offset and delta; 0 else. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern InvSpillRecord *spill_closed_records_inverse __asm__("DAT_004b9d20");

int inv_new_closed_spill(const InvSpillRecord *record, int *stack_offset, int *stack_delta)
{
  if ( record->before_position || record->after_position || !inv_spill_list_push(record, &spill_closed_records_inverse) )
    return 0;
  *stack_offset = record->stack_offset, *stack_delta = record->stack_delta;
  return 1;
}

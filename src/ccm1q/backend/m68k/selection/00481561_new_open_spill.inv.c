/* Inverse of new_open_spill (00481561), from its code: a spill record allocated, its fields
   0, pushed on the open records.  So the open list's head with fields 0 is popped back. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern InvSpillRecord *spill_open_records_inverse __asm__("DAT_004b9d38");

int inv_new_open_spill(const InvSpillRecord *record)
{
  if ( record->before_position || record->after_position || record->stack_offset || record->stack_delta )
    return 0;
  return inv_spill_list_push(record, &spill_open_records_inverse);
}

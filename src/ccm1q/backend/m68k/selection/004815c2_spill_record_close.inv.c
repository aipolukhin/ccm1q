/* Inverse of spill_record_close (004815c2), from its code: a record with an after position
   gets its region kept (keep_drop_region of its two positions), the after position 0, out
   of the open records (spill_list_unlink) and onto the closed ones (spill_list_push); 0 or
   a record without an after position nothing.  So: nothing (1); or (2) the closed list's
   head, its after position one of the stream's kept end markers (places), back into the
   open records at any of their places (the unlink's place lost): the ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern InvSpillRecord *spill_closed_close_inverse __asm__("DAT_004b9d20");

int inv_spill_record_close(const InvSpillRecord *record, const char *stream, int length, int *befores, int *before_count, int *afters, int *after_count, int max)
{
  int ways = 1;
  if ( record && !record->after_position && spill_closed_close_inverse == record && !record->previous )
    if ( inv_keep_drop_region_places(stream, length, befores, before_count, afters, after_count, max) )
      ways |= 2;
  return ways;
}

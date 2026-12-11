/* Inverse of push_source_listing (0041963c), from its code: the listing stream's position
   (ftell of DAT_004a3a4c, or zero when no stream opened) saved as the offset (DAT_004b71b8), the stream closed
   (close_stream_slot), a 12-byte record (malloc_or_fatal) of the stack (DAT_004a2e24), the
   offset and the line counter (DAT_004a3a48) pushed; the counter and the offset 0.  So the
   record on top gives the state before: the stack its word 0, the stream's position its
   word 1 (the offset before any: overwritten), the counter its word 2; the stream before
   any (closed: the slot 0).  1 with the record (the value), or 0 when the state is not the
   call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *listing_stack_push __asm__("DAT_004a2e24");
extern int listing_offset_push __asm__("DAT_004b71b8");
extern int listing_counter_push __asm__("DAT_004a3a48");
extern void *listing_stream_push __asm__("DAT_004a3a4c");

int inv_push_source_listing(const unsigned int *value, const unsigned int **stack_before, long *position, int *counter_before)
{
  if ( listing_stack_push != value || listing_offset_push || listing_counter_push || listing_stream_push )
    return 0;
  *stack_before = (const unsigned int *)value[0], *position = (long)value[1], *counter_before = (int)value[2];
  return 1;
}

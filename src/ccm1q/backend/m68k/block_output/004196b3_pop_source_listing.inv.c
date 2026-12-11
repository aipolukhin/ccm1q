/* Inverse of pop_source_listing (004196b3), from its code: the listing stream closed
   (close_stream_slot), the stack's top record (DAT_004a2e24) popped: the offset
   (DAT_004b71b8) its word 1, the line counter (DAT_004a3a48) its word 2, the stack its
   word 0; the record freed.  So the state after gives the record popped: its words the
   stack, the offset and the counter now (its address lost: freed); the offset and counter
   before any, the stream before any (the slot 0).  1 with words[3], or 0 when the stream
   slot is not 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *listing_stack_pop __asm__("DAT_004a2e24");
extern int listing_offset_pop __asm__("DAT_004b71b8");
extern int listing_counter_pop __asm__("DAT_004a3a48");
extern void *listing_stream_pop __asm__("DAT_004a3a4c");

int inv_pop_source_listing(unsigned int *words)
{
  words[0] = (unsigned int)listing_stack_pop, words[1] = (unsigned int)listing_offset_pop, words[2] = (unsigned int)listing_counter_pop;
  return !listing_stream_pop;
}

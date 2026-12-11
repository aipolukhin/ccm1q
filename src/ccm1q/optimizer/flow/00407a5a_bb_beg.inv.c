/* Inverse of bb_beg (00407a5a), from its code: the current block (DAT_004bd66c) flagged 8:
   a new block (new_block; its +4 2 after a fall-through or conditional end, kinds 1 and 3;
   kind 0 the template error) linked after it (its next the old one's), current; the value
   the current.  So a state before (the old current) is a member when: it is the value
   (not flagged 8); or flagged 8 with the value its next, a new block of its next before
   (inv_bb_beg_member).  1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_block_beg __asm__("DAT_004bd66c");

int inv_bb_beg_member(const unsigned int *old_current, const unsigned int *value, const unsigned int *old_next)
{
  if ( current_block_beg != value )
    return 0;
  if ( !(((const unsigned char *)old_current)[4] & 8) )
    return value == old_current;
  return (const unsigned int *)old_current[0] == value && (const unsigned int *)value[0] == old_next && value[1] == (((const unsigned char *)old_current)[36] == 1 || ((const unsigned char *)old_current)[36] == 3 ? 2u : 0u);
}

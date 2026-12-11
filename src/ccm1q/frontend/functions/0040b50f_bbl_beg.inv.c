/* Inverse of bbl_beg (0040b50f), from its code: (under opt_5b a dump line: not followed,
   -1) the current block (DAT_004bd66c) set to the given one for a new block (bb_beg)
   and given back, the new block's flags (+4) or-ed with 8, the value it.  So the trace
   (the one bb_beg call with the current block it saw and its value) and the current block
   now (as before) are a member when so and the value flagged (inv_bbl_beg_member: 1, or
   0); bb_beg's effects are its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_5b_bbl_beg __asm__("DAT_004be69b");
extern const unsigned int *current_block_bbl_beg __asm__("DAT_004bd66c");
int inv_bbl_beg_member(const unsigned int *block, const unsigned int *value, const unsigned int *current_before, const InvDriverCall *calls, int count)
{
  if ( opt_5b_bbl_beg )
    return -1;
  return count == 1 && calls[0].kind == INV_DRIVER_BB_BEG && calls[0].a == (unsigned int)block && calls[0].value == (unsigned int)value
         && (value[1] & 8) && current_block_bbl_beg == current_before;
}

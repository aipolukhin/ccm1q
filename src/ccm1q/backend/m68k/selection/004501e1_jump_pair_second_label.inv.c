/* Inverse of jump_pair_second_label (004501e1), from its code: the pair's second word,
   made a new internal name id when 0.  So an id comes from a pair that had it (bit 0), or
   from a pair with 0 when the id was made now (bit 1: the counter one past it). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int internal_label_counter_second __asm__("DAT_004b70b0");

int inv_jump_pair_second_label(int id)
{
  int before, after, ways = id ? 1 : 0;
  if ( id && !inv_ccm_new_internal_name_id(id, &before, &after) && after == internal_label_counter_second )
    ways |= 2;
  return ways;
}

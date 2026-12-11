/* Inverse of jump_pair_first_label (004501b6), from its code: the pair's first word, made
   a new internal name id when 0.  So an id comes from a pair that had it (bit 0 of the
   value: the counter as it is), or from a pair with 0 when the id was made now (bit 1:
   the counter one past it, inv_ccm_new_internal_name_id). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int internal_label_counter_first __asm__("DAT_004b70b0");

int inv_jump_pair_first_label(int id)
{
  int before, after, ways = id ? 1 : 0;
  if ( id && !inv_ccm_new_internal_name_id(id, &before, &after) && after == internal_label_counter_first )
    ways |= 2;
  return ways;
}

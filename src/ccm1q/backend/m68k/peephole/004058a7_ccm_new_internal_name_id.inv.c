/* Inverse of ccm_new_internal_name_id (004058a7), from its code: the value is
   internal_label_counter, which goes one up (back to 0: an internal error, report 0x229,
   which exits).

   inv_ccm_new_internal_name_id: the counter before and after the call that gave `id`
   (-1 for the id the counter's wrap would give). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_new_internal_name_id(int id, int *counter_before, int *counter_after)
{
  if ( id == -1 )
    return -1;
  *counter_before = id;
  *counter_after = id + 1;
  return 0;
}

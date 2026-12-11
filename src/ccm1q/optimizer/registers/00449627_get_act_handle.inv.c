/* Inverse of get_act_handle (00449627), from its code: an event index below the statement
   count (else the template error) looked up in the action handle table (DAT_004b8608,
   get_handle).  So a handle gives get_handle's indices below the count: their number, the
   first max in indices[]. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *action_handles_inverse __asm__("DAT_004b8608");
extern unsigned int statement_count_act __asm__("DAT_004bd648");

int inv_get_act_handle(const void *handle, unsigned int *indices, int max)
{
  int n = inv_get_handle((const unsigned char *const *)&action_handles_inverse, handle, indices, max), k, kept = 0;
  for ( k = 0; k < n && k < max; ++k )
    if ( indices[k] < statement_count_act )
      indices[kept++] = indices[k];
  return kept;
}

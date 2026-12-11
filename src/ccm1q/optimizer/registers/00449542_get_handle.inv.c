/* Inverse of get_handle (00449542), from its code: the event index walked down the table's
   chunks (counts) to its entry (+8 + 4 i; past the chunks the template error).  So a handle
   gives the indices of the entries holding it: their number, the first max in indices[]. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_get_handle(const unsigned char *const *table, const void *handle, unsigned int *indices, int max)
{
  const unsigned char *chunk;
  unsigned int base = 0, k;
  int n = 0;
  for ( chunk = *table; chunk; base += *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk )
    for ( k = 0; k < *(const unsigned short *)(chunk + 4); ++k )
      if ( ((const void *const *)(chunk + 8))[k] == handle && n++ < max )
        indices[n - 1] = base + k;
  return n;
}

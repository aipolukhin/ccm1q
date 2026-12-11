/* Inverse of clear_pair (00455f26), from its code: the record's first 2 words 0, the value the
   record.  So the words before any; 1 when they are 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_clear_pair(const unsigned int *record)
{
  int k;
  for ( k = 0; k < 2; ++k )
    if ( record[k] )
      return 0;
  return 1;
}

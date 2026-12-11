/* Inverse of clear_quad_block (0046dd83), from its code: the record's first 4 words 0, the value the
   record.  So the words before any; 1 when they are 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_clear_quad_block(const unsigned int *record)
{
  int k;
  for ( k = 0; k < 4; ++k )
    if ( record[k] )
      return 0;
  return 1;
}

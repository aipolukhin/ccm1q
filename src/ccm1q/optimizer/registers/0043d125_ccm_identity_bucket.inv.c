/* Inverse of ccm_identity_bucket (0043d125), from its code: the table DAT_004b81d0 at the
   identity modulo 251.  So a bucket gives the residues whose entry it is (*residues, their
   number): the identities those residues plus multiples of 251. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int identity_buckets_inverse[251] __asm__("DAT_004b81d0");

int inv_ccm_identity_bucket(int value, unsigned int *residues, int max)
{
  int r, n = 0;
  for ( r = 0; r < 251; ++r )   /* (the table's own residues: a lookup's inverse) */
    if ( identity_buckets_inverse[r] == value && n < max )
      residues[n++] = (unsigned int)r;
  return n;
}

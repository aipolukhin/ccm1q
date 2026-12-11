/* Inverse of set_ian_asn (00406678), from its code: the input's entry (as get_ian_asn's)
   gets the flags ORed in, and a minimum below its own (signed) in; the value the minimum
   then, else the index.  So the entry after and the value give: the flags before the
   after's with the given bits any (*flags_free); (1) the minimum taken (the value the
   minimum, the entry's it): the minimum before any above it; (2) kept: the minimum before
   the entry's (not above the given), the value the index.  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_ian_asn(int entry_minimum, unsigned int entry_flags, unsigned int index, int minimum, unsigned int flags, unsigned int value, unsigned int *flags_free)
{
  int ways = 0;
  if ( (entry_flags & flags) != flags )
    return 0;
  *flags_free = flags;
  if ( entry_minimum == minimum && value == (unsigned int)minimum )
    ways |= 1;
  if ( entry_minimum <= minimum && value == index )
    ways |= 2;
  return ways;
}

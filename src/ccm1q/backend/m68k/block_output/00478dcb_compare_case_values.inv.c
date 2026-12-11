/* Inverse of compare_case_values (00478dcb), from its code: the second word against the
   first (unsigned): -1 below, 0 equal, 1 above (a qsort comparator).  So for the first
   word and a value the second words are an interval [*low, *high]: 1, or 0 for none. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_compare_case_values(unsigned int first, int value, unsigned int *low, unsigned int *high)
{
  if ( value == -1 )
    return first ? (*low = 0, *high = first - 1, 1) : 0;
  if ( value == 0 )
    return *low = *high = first, 1;
  if ( value == 1 )
    return first != 0xffffffffu ? (*low = first + 1, *high = 0xffffffffu, 1) : 0;
  return 0;
}

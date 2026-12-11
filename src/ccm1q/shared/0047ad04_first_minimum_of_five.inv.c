/* Inverse of first_minimum_of_five (0047ad04), from its code: 1 when the first is not above
   the four after it, 2 when the second is not above the three after it, 3, 4 (the fourth
   not above the fifth) likewise, else 5.  So a value k is the family where the k-th is not
   above all after it and each before it is above one after it, i.e. the k-th is the first
   minimum (inv_first_minimum_of_five_holds: 1 when the five give the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_first_minimum_of_five_holds(const int *values, int value)
{
  int k, j;
  if ( value < 1 || value > 5 )
    return 0;
  for ( k = 0; k < 5; ++k )
  {
    int least = 1;
    for ( j = k + 1; j < 5; ++j )
      least &= values[j] >= values[k];
    if ( least )
      return value == k + 1;
  }
  return 0;
}

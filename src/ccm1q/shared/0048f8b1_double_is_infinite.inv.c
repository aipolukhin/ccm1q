/* Inverse of double_is_infinite (0048f8b1), from its code: a two-word double (high word
   first) whose high word without the sign is 0x7ff00000 and low word zero.  So value 1 has
   two preimages (either sign), value 0 every other pair (inv_double_is_infinite_holds: 1
   when the pair gives the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_double_is_infinite_holds(const unsigned int *words, int value)
{
  return ((words[0] & 0x7fffffffu) == 0x7ff00000u && !words[1]) == (value != 0);
}

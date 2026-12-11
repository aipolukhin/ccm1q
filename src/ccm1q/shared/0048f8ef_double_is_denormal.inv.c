/* Inverse of double_is_denormal (0048f8ef), from its code: a two-word double (high word
   first) whose exponent (high word 0x7ff00000) is zero and whose mantissa (the high word's
   0xfffff, the low word) is not.  So value 1 is that family (either sign, 2^52 - 1
   mantissas each), value 0 the rest (inv_double_is_denormal_holds: 1 when the pair gives
   the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_double_is_denormal_holds(const unsigned int *words, int value)
{
  return (!(words[0] & 0x7ff00000u) && ((words[0] & 0xfffffu) || words[1])) == (value != 0);
}

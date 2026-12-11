/* Inverse of clear_word_pair (004493f5), from its code: the two words at the pointer set 0, the
   value the pointer.  So the words before are any (two lost words), the value the pointer
   and the words now 0 (inv_clear_word_pair_holds: 1 when they are, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_clear_word_pair_holds(const unsigned int *pair, const unsigned int *value)
{
  return value == pair && !pair[0] && !pair[1];
}

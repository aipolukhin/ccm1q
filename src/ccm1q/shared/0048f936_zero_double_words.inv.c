/* Inverse of zero_double_words (0048f936), from its code: the two words set to zero; the
   value the pair.  So the words before are lost (any); now both zero and the value the
   pair (inv_zero_double_words_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_zero_double_words_holds(const unsigned int *words, const unsigned int *value)
{
  return value == words && !words[0] && !words[1];
}

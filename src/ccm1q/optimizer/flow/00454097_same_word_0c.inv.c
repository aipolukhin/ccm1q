/* Inverse of same_word_0c (00454097), from its code: whether two records' words +0x0c are
   equal.  So for a first record and a value the second's word is the first's (1) or any
   other (0): inv_same_word_0c_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_same_word_0c_holds(const unsigned int *first, const unsigned int *second, int value)
{
  return (first[3] == second[3]) == (value != 0);
}

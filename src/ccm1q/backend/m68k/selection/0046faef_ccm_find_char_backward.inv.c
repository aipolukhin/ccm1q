/* Inverse of ccm_find_char_backward (0046faef), from its code: from the start downward,
   the first place holding the wanted character, or 0 after a NUL that is not it.  So a
   result (or, for 0, the NUL the scan stopped at) is reached from the starts at it and
   above it up to the last one before the next wanted character or NUL (strcspn): the
   last start. */
#include "ccm1q_raw.h"
#include "inverse.h"

const char *inv_ccm_find_char_backward(const char *at, char wanted)
{
  char reject[2];
  reject[0] = wanted, reject[1] = 0;
  return at + strcspn(at + 1, reject);
}

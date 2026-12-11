/* Inverse of copy_words8 (004291da), from its code: both words read, then written; the
   second its value.  So the words read are the destination's. */
#include "ccm1q_raw.h"
#include "inverse.h"

unsigned int inv_copy_words8(const unsigned int *destination, unsigned int *read)
{
  read[0] = destination[0], read[1] = destination[1];
  return read[1];
}

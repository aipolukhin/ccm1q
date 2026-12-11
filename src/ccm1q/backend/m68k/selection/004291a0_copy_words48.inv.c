/* Inverse of copy_words48 (004291a0), from its code: twelve words copied one by one,
   forward (an overlap copies the words already written).  So the words it read are the
   destination's twelve words. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_copy_words48(const unsigned int *destination, unsigned int *read)
{
  memcpy(read, destination, 48);
}

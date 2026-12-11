/* Inverse of falls_into (0040a454), from its code: whether a block's next (+0) is the
   other.  So for the block the value gives the other: its next (1) or any else (0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_falls_into_holds(const unsigned int *block, const void *other, int value)
{
  return ((const void *)block[0] == other) == (value != 0);
}

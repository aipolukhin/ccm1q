/* Inverse of ccm_copy_backward (0046fab8), from its code: bytes copied downward from the
   source to the destination up to and with a NUL.  So the bytes read are the
   destination's from it downward to its NUL: their number, read[k] the k-th. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_copy_backward(const char *destination, char *read, int max)
{
  int k = 0;
  do
    read[k] = destination[-k];
  while ( read[k++] && k < max );
  return k;
}

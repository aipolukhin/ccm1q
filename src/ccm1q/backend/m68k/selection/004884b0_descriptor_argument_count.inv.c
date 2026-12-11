/* Inverse of descriptor_argument_count (004884b0), from its code: bits 2..16 of the
   descriptor word.  A count 0..0x7fff comes from the words with those bits (care
   0x1fffc, bits count << 2), any others; a larger one from none. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_descriptor_argument_count(unsigned int count, unsigned int *care, unsigned int *bits)
{
  *care = 0x1fffc;
  *bits = count << 2;
  return count <= 0x7fff;
}

/* Inverse of descriptor_count_applies (004885c1), from its code: 0 exactly for the words
   with flag 2 and no count (bits 1..16 = 2), 1 for the rest. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_descriptor_count_applies(unsigned int *care, unsigned int *bits)
{
  *care = 0x1fffe;
  *bits = 2;
}

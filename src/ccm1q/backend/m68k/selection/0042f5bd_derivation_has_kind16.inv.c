/* Inverse of derivation_has_kind16 (0042f5bd), from its code: the derivation kind's bit
   0x10.  So the headers giving a value are those whose kind has the bit as *bits. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_derivation_has_kind16(int value, unsigned int *care, unsigned int *bits)
{
  *care = 0x10, *bits = value ? 0x10 : 0;
}

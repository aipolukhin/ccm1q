/* Inverse of derivation_has_kind8 (0042f58d), from its code: the derivation kind's bit 8.
   So the headers giving a value are those whose kind (ccm_derivation_kind, inverted by
   inv_ccm_derivation_kind) has the bit under *care as *bits. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_derivation_has_kind8(int value, unsigned int *care, unsigned int *bits)
{
  *care = 8, *bits = value ? 8 : 0;
}

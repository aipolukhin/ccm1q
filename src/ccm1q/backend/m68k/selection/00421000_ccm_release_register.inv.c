/* Inverse of ccm_release_register (00421000), from its code: the value is the complement
   of the register's mask, the busy mask keeps only its bits.  So the registers are those
   whose mask is the value's complement, and the busy mask before had the busy bits and any
   of the released ones (*free_bits). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int register_masks_release[24] __asm__("DAT_004bc490");

int inv_ccm_release_register(unsigned int kept_mask, unsigned int *free_bits, InvValueSet *registers)
{
  int k;
  *free_bits = ~kept_mask;
  registers->except = 0, registers->count = 0;
  for ( k = 0; k < 24; ++k )
    if ( ~register_masks_release[k] == kept_mask )
      registers->value[registers->count++] = k;
  return registers->count;
}

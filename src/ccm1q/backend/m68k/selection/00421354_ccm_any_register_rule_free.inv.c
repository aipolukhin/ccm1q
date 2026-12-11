/* Inverse of ccm_any_register_rule_free (00421354), from its code: 1 when a rule of the
   list has a register whose mask misses busy | taken.  So the states giving 0 are those
   whose busy | taken meets every rule's mask; inv_ccm_any_register_rule_free gives the
   masks (their number), inv_ccm_any_register_rule_free_holds the value for a busy | taken. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int register_masks_free[24] __asm__("DAT_004bc490");

int inv_ccm_any_register_rule_free(void **records, unsigned int *masks, int max)
{
  int n = 0;
  for ( ; *records && n < max; ++records )
    masks[n++] = register_masks_free[((unsigned char *)*records)[6]];
  return n;
}

int inv_ccm_any_register_rule_free_holds(const unsigned int *masks, int n, unsigned int used)
{
  int k;
  for ( k = 0; k < n; ++k )
    if ( !(masks[k] & used) )
      return 1;
  return 0;
}

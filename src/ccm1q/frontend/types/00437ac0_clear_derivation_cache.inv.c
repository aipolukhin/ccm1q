/* Inverse of clear_derivation_cache (00437ac0), from its code: the 128 shared derivation
   tables (DAT_004b7fc0) set to none; the value the last index, 127.  So the tables before
   are lost (any); now none and the value 127 (inv_clear_derivation_cache_holds: 1 when so,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern void *derivation_cache_clear[128] __asm__("DAT_004b7fc0");
int inv_clear_derivation_cache_holds(int value)
{
  int k;
  for ( k = 0; k < 128; ++k )
    if ( derivation_cache_clear[k] )
      return 0;
  return value == 127;
}

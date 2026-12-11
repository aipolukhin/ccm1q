/* Inverse of init_integer_kinds (004859ce), from its code: the 16 integer kind flags
   DAT_004bb8b0 cleared, then those of kinds 2, 3, 4, 5, 9 and 11 set; the value 15.  So the
   flags before are lost (any); now exactly those, the value 15
   (inv_init_integer_kinds_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char integer_kinds_init[16] __asm__("DAT_004bb8b0");
int inv_init_integer_kinds_holds(int value)
{
  int k;
  for ( k = 0; k < 16; ++k )
    if ( integer_kinds_init[k] != (k == 2 || k == 3 || k == 4 || k == 5 || k == 9 || k == 11) )
      return 0;
  return value == 15;
}

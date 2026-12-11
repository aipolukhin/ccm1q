/* Inverse of clear_globals_70b8 (004078d0), from its code: DAT_004b70b8 and DAT_004b70bc
   0.  So their values before any; 1 when they are 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int globals_70b8[2] __asm__("DAT_004b70b8");

int inv_clear_globals_70b8(void)
{
  return !globals_70b8[0] && !globals_70b8[1];
}

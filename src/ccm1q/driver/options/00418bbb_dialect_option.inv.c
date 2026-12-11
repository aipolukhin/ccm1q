/* Inverse of dialect_option (00418bbb), from its code: the value opt_50_dialect
   (DAT_004be690, a signed byte).  So the value is that byte: 1 when it is, 0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_50_dialect_option __asm__("DAT_004be690");
int inv_dialect_option_holds(int value)
{
  return value == opt_50_dialect_option;
}

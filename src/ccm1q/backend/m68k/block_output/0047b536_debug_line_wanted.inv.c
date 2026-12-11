/* Inverse of debug_line_wanted (0047b536), from its code: opt_32 and (no opt_34, or a
   symbol whose class (+0x14) is outside 32..79 and not 80 or 101).  So the symbols giving
   a value are read by that (inv_debug_line_wanted_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_32_wanted __asm__("DAT_004be672");
extern char opt_34_wanted __asm__("DAT_004be674");

int inv_debug_line_wanted_holds(const unsigned char *symbol, int value)
{
  int c = symbol ? (signed char)symbol[20] : 0;
  int got = opt_32_wanted && (!opt_34_wanted || (symbol && (c < 32 || c > 79) && c != 80 && c != 101));
  return got == (value != 0);
}

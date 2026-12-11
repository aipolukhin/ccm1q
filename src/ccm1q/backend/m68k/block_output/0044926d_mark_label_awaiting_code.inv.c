/* Inverse of mark_label_awaiting_code (0044926d), from its code: a label symbol's flags
   (+8) get 0x2000; none: nothing.  So the symbol after (flag set) before had the bit any:
   1, 0 when the flag is not set (2 for no symbol). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_mark_label_awaiting_code(const unsigned int *symbol)
{
  return !symbol ? 2 : (symbol[2] & 0x2000) != 0;
}

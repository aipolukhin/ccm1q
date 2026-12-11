/* Inverse of get_state (00439914), from its code: the value is the rule mode (DAT_004b81c4).
   So the rule mode is the value. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int rule_mode_get __asm__("DAT_004b81c4");

void inv_get_state(int value)
{
  rule_mode_get = value;
}

/* Inverse of set_rule_mode (004398e0), from its code: the previous rule mode its value,
   the mode stored and its tables selected.  So the mode is rule_mode now (its tables must
   agree with its class: inv_select_rule_mode_tables), the rule mode before the value. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int rule_mode_set __asm__("DAT_004b81c4");

int inv_set_rule_mode(int value, int *mode, int *mode_before)
{
  *mode = rule_mode_set, *mode_before = value;
  return inv_select_rule_mode_tables() == (rule_mode_set != 0);
}

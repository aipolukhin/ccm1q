/* Inverse of rule_mode_tables_front (00480ed7), from its code: rule_mode_tables_a..d of
   the mode.  So their inverses must agree: the mode's class (1 nonzero, 0), or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_rule_mode_tables_front(void)
{
  int a = inv_rule_mode_tables_a(), b = inv_rule_mode_tables_b(), c = inv_rule_mode_tables_c(), d = inv_rule_mode_tables_d();
  return a == b && b == c && c == d ? a : -1;
}

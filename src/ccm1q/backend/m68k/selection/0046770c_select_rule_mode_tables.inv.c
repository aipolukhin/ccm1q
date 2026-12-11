/* Inverse of select_rule_mode_tables (0046770c), from its code: the front and back rule
   tables of the mode.  So both inverses must agree: the mode's class, or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_select_rule_mode_tables(void)
{
  int front = inv_rule_mode_tables_front();
  return front == inv_rule_mode_tables_back() ? front : -1;
}

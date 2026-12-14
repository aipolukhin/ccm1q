#include "m68k_selection.h"

void select_bit_operation_rules(int use_volatile_rules)
{
  select_bit_test_rules(use_volatile_rules);
  select_bit_clear_rules(use_volatile_rules);
  select_bit_set_rules(use_volatile_rules);
  select_bit_toggle_rules(use_volatile_rules);
}

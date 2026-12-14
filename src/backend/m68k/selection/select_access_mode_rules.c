#include "m68k_selection.h"

void select_access_mode_rules(int use_volatile_rules)
{
  select_bit_operation_rules(use_volatile_rules);
  select_assignment_operand_rules(use_volatile_rules);
}

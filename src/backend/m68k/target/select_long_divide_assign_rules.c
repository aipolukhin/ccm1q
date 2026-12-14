#include "compiler_abi.h"

extern SdsInstructionRule *unsigned_long_divide_rule_slot;
extern SdsInstructionRule unsigned_long_divide_in_place_rule;
extern SdsInstructionRule *signed_long_divide_rule_slot;
extern SdsInstructionRule signed_long_divide_in_place_rule;

void select_long_divide_assign_rules(void)
{
  unsigned_long_divide_rule_slot = &unsigned_long_divide_in_place_rule;
  signed_long_divide_rule_slot = &signed_long_divide_in_place_rule;
}

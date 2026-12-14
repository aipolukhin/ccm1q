#include "compiler_abi.h"
#include "target_profile.h"

extern SdsInstructionRule *add_displacement_rule_slot;
extern SdsInstructionRule indexed_add_displacement_rule;
void select_displacement_address_form(void)
{
  add_displacement_rule_slot = &indexed_add_displacement_rule;
}

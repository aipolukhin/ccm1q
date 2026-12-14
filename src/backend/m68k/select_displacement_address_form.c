#include "compiler_abi.h"
#include "target_profile.h"

extern int add_displacement_rule_slot;
extern char indexed_add_displacement_rule;
void select_displacement_address_form(void)
{
  add_displacement_rule_slot = (int)&indexed_add_displacement_rule;
}

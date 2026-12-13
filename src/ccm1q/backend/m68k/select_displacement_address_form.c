#include "compiler_abi.h"
extern int add_displacement_rule_slot;
extern char indexed_add_displacement_rule;
void select_displacement_address_form();

void select_displacement_address_form()
{
  add_displacement_rule_slot = (int)&indexed_add_displacement_rule;
}

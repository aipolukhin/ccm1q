#include "m68k_selection.h"

extern int instruction_rule_mode;

int set_instruction_rule_mode(int mode)
{
  int previous_mode = instruction_rule_mode;

  instruction_rule_mode = mode;
  select_access_mode_rules(mode);
  return previous_mode;
}

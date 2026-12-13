#include "compiler_abi.h"
extern int rule_mode;
extern unsigned int select_rule_mode_tables(int);
int set_rule_mode(int mode)
{
  int previous_mode;

  previous_mode = rule_mode;
  rule_mode = mode;
  select_rule_mode_tables(mode);
  return previous_mode;
}

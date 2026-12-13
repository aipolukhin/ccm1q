#include "compiler_abi.h"

unsigned int rule_mode_tables_front(int);
unsigned int rule_mode_tables_back(int);
int select_rule_mode_tables(int mode)
{
  rule_mode_tables_front(mode);
  return rule_mode_tables_back(mode);
}

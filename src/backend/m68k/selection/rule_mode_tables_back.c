#include "compiler_abi.h"

unsigned int rule_mode_tables_e(int);
int rule_mode_tables_back(int mode)
{
  return rule_mode_tables_e(mode);
}

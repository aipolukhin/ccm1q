#include "compiler_abi.h"
extern unsigned int __cdecl rule_mode_tables_e(int);
int __cdecl rule_mode_tables_back(int mode);

int __cdecl rule_mode_tables_back(int mode)
{
  return rule_mode_tables_e(mode);
}

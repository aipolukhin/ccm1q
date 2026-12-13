#include "compiler_abi.h"
extern unsigned int __cdecl rule_mode_tables_a(int);
extern unsigned int __cdecl rule_mode_tables_b(int);
extern unsigned int __cdecl rule_mode_tables_c(int);
extern unsigned int __cdecl rule_mode_tables_d(int);
int __cdecl rule_mode_tables_front(int mode);

int __cdecl rule_mode_tables_front(int mode)
{
  rule_mode_tables_a(mode);
  rule_mode_tables_b(mode);
  rule_mode_tables_c(mode);
  return rule_mode_tables_d(mode);
}

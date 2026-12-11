/* 004398e0 set_rule_mode (READ: stores the rule mode (DAT_004b81c4), selects its tables, returns the previous mode; 00439929 from opt_1f, crunch 1 around some nodes) */
#include "ccm1q_raw.h"
extern int rule_mode __asm__("DAT_004b81c4");
extern _DWORD __cdecl select_rule_mode_tables(int) __asm__("FUN_0046770c");
int __cdecl set_rule_mode(int mode) __asm__("FUN_004398e0");

int __cdecl set_rule_mode(int mode)
{
  int previous_mode; // [esp+Ch] [ebp-4h]

  previous_mode = rule_mode;
  rule_mode = mode;
  select_rule_mode_tables(mode);
  return previous_mode;
}

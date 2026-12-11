/* 0046770c select_rule_mode_tables (READ: rule_mode_tables_front and _back with the mode) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl rule_mode_tables_front(int) __asm__("FUN_00480ed7");
extern _DWORD __cdecl rule_mode_tables_back(int) __asm__("FUN_004813c0");
int __cdecl select_rule_mode_tables(int mode) __asm__("FUN_0046770c");

int __cdecl select_rule_mode_tables(int mode)
{
  rule_mode_tables_front(mode);
  return rule_mode_tables_back(mode);
}

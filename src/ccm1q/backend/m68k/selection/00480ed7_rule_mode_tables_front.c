/* 00480ed7 rule_mode_tables_front (READ: rule_mode_tables_a..d with the mode) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl rule_mode_tables_a(int) __asm__("FUN_00480f12");
extern _DWORD __cdecl rule_mode_tables_b(int) __asm__("FUN_00480f40");
extern _DWORD __cdecl rule_mode_tables_c(int) __asm__("FUN_00481040");
extern _DWORD __cdecl rule_mode_tables_d(int) __asm__("FUN_00481140");
int __cdecl rule_mode_tables_front(int mode) __asm__("FUN_00480ed7");

int __cdecl rule_mode_tables_front(int mode)
{
  rule_mode_tables_a(mode);
  rule_mode_tables_b(mode);
  rule_mode_tables_c(mode);
  return rule_mode_tables_d(mode);
}

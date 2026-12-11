/* 004813c0 rule_mode_tables_back (READ: rule_mode_tables_e with the mode) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl rule_mode_tables_e(int) __asm__("FUN_004813d7");
int __cdecl rule_mode_tables_back(int mode) __asm__("FUN_004813c0");

int __cdecl rule_mode_tables_back(int mode)
{
  return rule_mode_tables_e(mode);
}

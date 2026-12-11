/* 0043422a rule_register_supports (READ: a register rule of the wanted register (any when negative) for the type class) */
#include "ccm1q_raw.h"
extern int register_rules __asm__("DAT_004bc610");
int __cdecl rule_register_supports(int wanted_register, char type_class) __asm__("FUN_0043422a");

int __cdecl rule_register_supports(int wanted_register, char type_class)
{
  int *rule; // [esp+Ch] [ebp-8h]

  for ( rule = &register_rules; *rule; ++rule )
  {
    if ( (wanted_register < 0 || *(unsigned __int8 *)(*rule + 6) == wanted_register) && (*(_DWORD *)*rule & (1 << type_class)) != 0 )
      return 1;
  }
  return 0;
}

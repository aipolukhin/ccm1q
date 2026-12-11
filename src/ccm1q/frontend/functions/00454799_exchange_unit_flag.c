/* 00454799 exchange_unit_flag (READ: the byte DAT_004b868c set to the argument, the value its old byte (begin_unit, dofunc)) */
#include "ccm1q_raw.h"
extern char ccm1q_ref_004b868c __asm__("DAT_004b868c");
int __cdecl exchange_unit_flag(char unit_flag) __asm__("FUN_00454799");

int __cdecl exchange_unit_flag(char unit_flag)
{
  int previous_flag; // [esp+Ch] [ebp-4h]

  previous_flag = ccm1q_ref_004b868c;
  ccm1q_ref_004b868c = unit_flag;
  return previous_flag;
}

/* 00480f12 rule_mode_tables_a (READ: rule mode nonzero: a rule table pointer 0, else 004b0310) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b0478 __asm__("PTR_DAT_004b0478");
extern _UNKNOWN ccm1q_ref_004b0310 __asm__("DAT_004b0310");
void __cdecl rule_mode_tables_a(int mode) __asm__("FUN_00480f12");

void __cdecl rule_mode_tables_a(int mode)
{
  if ( mode )
    ccm1q_ref_004b0478 = nullptr;
  else
    ccm1q_ref_004b0478 = &ccm1q_ref_004b0310;
}

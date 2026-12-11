/* 004813d7 rule_mode_tables_e (READ: rule mode: three rule table pointers, each one of two tables) */
#include "ccm1q_raw.h"
extern _UNKNOWN *assign_rules __asm__("PTR_DAT_004b38e8");
extern _UNKNOWN ccm1q_ref_004b3af0 __asm__("DAT_004b3af0");
extern _UNKNOWN ccm1q_ref_004b34c8 __asm__("DAT_004b34c8");
extern _UNKNOWN *ccm1q_ref_004b38f8 __asm__("PTR_DAT_004b38f8");
extern _UNKNOWN ccm1q_ref_004b3b08 __asm__("DAT_004b3b08");
extern _UNKNOWN ccm1q_ref_004b3528 __asm__("DAT_004b3528");
extern _UNKNOWN *ccm1q_ref_004b3914 __asm__("PTR_DAT_004b3914");
extern _UNKNOWN ccm1q_ref_004b3b20 __asm__("DAT_004b3b20");
extern _UNKNOWN ccm1q_ref_004b35d0 __asm__("DAT_004b35d0");
void __cdecl rule_mode_tables_e(int mode) __asm__("FUN_004813d7");

void __cdecl rule_mode_tables_e(int mode)
{
  if ( mode )
    assign_rules = &ccm1q_ref_004b3af0;
  else
    assign_rules = &ccm1q_ref_004b34c8;
  if ( mode )
    ccm1q_ref_004b38f8 = &ccm1q_ref_004b3b08;
  else
    ccm1q_ref_004b38f8 = &ccm1q_ref_004b3528;
  if ( mode )
    ccm1q_ref_004b3914 = &ccm1q_ref_004b3b20;
  else
    ccm1q_ref_004b3914 = &ccm1q_ref_004b35d0;
}

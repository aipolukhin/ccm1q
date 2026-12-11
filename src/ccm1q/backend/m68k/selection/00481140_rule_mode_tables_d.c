/* 00481140 rule_mode_tables_d (READ: rule mode: six rule table pointers, each one of two tables) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b1ac8 __asm__("PTR_DAT_004b1ac8");
extern _UNKNOWN ccm1q_ref_004b1968 __asm__("DAT_004b1968");
extern _UNKNOWN ccm1q_ref_004b1998 __asm__("DAT_004b1998");
extern _UNKNOWN *ccm1q_ref_004b1acc __asm__("PTR_DAT_004b1acc");
extern _UNKNOWN ccm1q_ref_004b19b0 __asm__("DAT_004b19b0");
extern _UNKNOWN *ccm1q_ref_004b1adc __asm__("PTR_DAT_004b1adc");
extern _UNKNOWN ccm1q_ref_004b1a10 __asm__("DAT_004b1a10");
extern _UNKNOWN *ccm1q_ref_004b1ae0 __asm__("PTR_DAT_004b1ae0");
extern _UNKNOWN ccm1q_ref_004b1a28 __asm__("DAT_004b1a28");
extern _UNKNOWN *ccm1q_ref_004b1ae4 __asm__("PTR_DAT_004b1ae4");
extern _UNKNOWN ccm1q_ref_004b1a40 __asm__("DAT_004b1a40");
extern _UNKNOWN *ccm1q_ref_004b1ae8 __asm__("PTR_DAT_004b1ae8");
extern _UNKNOWN ccm1q_ref_004b1a58 __asm__("DAT_004b1a58");
void __cdecl rule_mode_tables_d(int mode) __asm__("FUN_00481140");

void __cdecl rule_mode_tables_d(int mode)
{
  if ( mode )
    ccm1q_ref_004b1ac8 = &ccm1q_ref_004b1968;
  else
    ccm1q_ref_004b1ac8 = &ccm1q_ref_004b1998;
  if ( mode )
    ccm1q_ref_004b1acc = &ccm1q_ref_004b1968;
  else
    ccm1q_ref_004b1acc = &ccm1q_ref_004b19b0;
  if ( mode )
    ccm1q_ref_004b1adc = &ccm1q_ref_004b1968;
  else
    ccm1q_ref_004b1adc = &ccm1q_ref_004b1a10;
  if ( mode )
    ccm1q_ref_004b1ae0 = &ccm1q_ref_004b1968;
  else
    ccm1q_ref_004b1ae0 = &ccm1q_ref_004b1a28;
  if ( mode )
    ccm1q_ref_004b1ae4 = &ccm1q_ref_004b1968;
  else
    ccm1q_ref_004b1ae4 = &ccm1q_ref_004b1a40;
  if ( mode )
    ccm1q_ref_004b1ae8 = &ccm1q_ref_004b1968;
  else
    ccm1q_ref_004b1ae8 = &ccm1q_ref_004b1a58;
}

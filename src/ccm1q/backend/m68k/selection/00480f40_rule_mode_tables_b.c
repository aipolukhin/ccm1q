/* 00480f40 rule_mode_tables_b (READ: rule mode: seven rule table pointers, each one of two tables) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b16d0 __asm__("PTR_DAT_004b16d0");
extern _UNKNOWN ccm1q_ref_004b1520 __asm__("DAT_004b1520");
extern _UNKNOWN ccm1q_ref_004b1508 __asm__("DAT_004b1508");
extern _UNKNOWN *ccm1q_ref_004b16e4 __asm__("PTR_DAT_004b16e4");
extern _UNKNOWN ccm1q_ref_004b1550 __asm__("DAT_004b1550");
extern _UNKNOWN ccm1q_ref_004b1580 __asm__("DAT_004b1580");
extern _UNKNOWN *ccm1q_ref_004b16e8 __asm__("PTR_DAT_004b16e8");
extern _UNKNOWN ccm1q_ref_004b1598 __asm__("DAT_004b1598");
extern _UNKNOWN *ccm1q_ref_004b16fc __asm__("PTR_DAT_004b16fc");
extern _UNKNOWN ccm1q_ref_004b1610 __asm__("DAT_004b1610");
extern _UNKNOWN *ccm1q_ref_004b1700 __asm__("PTR_DAT_004b1700");
extern _UNKNOWN ccm1q_ref_004b1628 __asm__("DAT_004b1628");
extern _UNKNOWN *ccm1q_ref_004b1704 __asm__("PTR_DAT_004b1704");
extern _UNKNOWN ccm1q_ref_004b1640 __asm__("DAT_004b1640");
extern _UNKNOWN *ccm1q_ref_004b1708 __asm__("PTR_DAT_004b1708");
extern _UNKNOWN ccm1q_ref_004b1658 __asm__("DAT_004b1658");
void __cdecl rule_mode_tables_b(int mode) __asm__("FUN_00480f40");

void __cdecl rule_mode_tables_b(int mode)
{
  if ( mode )
    ccm1q_ref_004b16d0 = &ccm1q_ref_004b1520;
  else
    ccm1q_ref_004b16d0 = &ccm1q_ref_004b1508;
  if ( mode )
    ccm1q_ref_004b16e4 = &ccm1q_ref_004b1550;
  else
    ccm1q_ref_004b16e4 = &ccm1q_ref_004b1580;
  if ( mode )
    ccm1q_ref_004b16e8 = &ccm1q_ref_004b1550;
  else
    ccm1q_ref_004b16e8 = &ccm1q_ref_004b1598;
  if ( mode )
    ccm1q_ref_004b16fc = &ccm1q_ref_004b1550;
  else
    ccm1q_ref_004b16fc = &ccm1q_ref_004b1610;
  if ( mode )
    ccm1q_ref_004b1700 = &ccm1q_ref_004b1550;
  else
    ccm1q_ref_004b1700 = &ccm1q_ref_004b1628;
  if ( mode )
    ccm1q_ref_004b1704 = &ccm1q_ref_004b1550;
  else
    ccm1q_ref_004b1704 = &ccm1q_ref_004b1640;
  if ( mode )
    ccm1q_ref_004b1708 = &ccm1q_ref_004b1550;
  else
    ccm1q_ref_004b1708 = &ccm1q_ref_004b1658;
}

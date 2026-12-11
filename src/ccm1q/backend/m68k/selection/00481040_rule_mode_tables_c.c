/* 00481040 rule_mode_tables_c (READ: rule mode: seven rule table pointers, each one of two tables) */
#include "ccm1q_raw.h"
extern _UNKNOWN *ccm1q_ref_004b18e8 __asm__("PTR_DAT_004b18e8");
extern _UNKNOWN ccm1q_ref_004b1738 __asm__("DAT_004b1738");
extern _UNKNOWN ccm1q_ref_004b1720 __asm__("DAT_004b1720");
extern _UNKNOWN *ccm1q_ref_004b18fc __asm__("PTR_DAT_004b18fc");
extern _UNKNOWN ccm1q_ref_004b1768 __asm__("DAT_004b1768");
extern _UNKNOWN ccm1q_ref_004b1798 __asm__("DAT_004b1798");
extern _UNKNOWN *ccm1q_ref_004b1900 __asm__("PTR_DAT_004b1900");
extern _UNKNOWN ccm1q_ref_004b17b0 __asm__("DAT_004b17b0");
extern _UNKNOWN *ccm1q_ref_004b1914 __asm__("PTR_DAT_004b1914");
extern _UNKNOWN ccm1q_ref_004b1828 __asm__("DAT_004b1828");
extern _UNKNOWN *ccm1q_ref_004b1918 __asm__("PTR_DAT_004b1918");
extern _UNKNOWN ccm1q_ref_004b1840 __asm__("DAT_004b1840");
extern _UNKNOWN *ccm1q_ref_004b191c __asm__("PTR_DAT_004b191c");
extern _UNKNOWN ccm1q_ref_004b1858 __asm__("DAT_004b1858");
extern _UNKNOWN *ccm1q_ref_004b1920 __asm__("PTR_DAT_004b1920");
extern _UNKNOWN ccm1q_ref_004b1870 __asm__("DAT_004b1870");
void __cdecl rule_mode_tables_c(int mode) __asm__("FUN_00481040");

void __cdecl rule_mode_tables_c(int mode)
{
  if ( mode )
    ccm1q_ref_004b18e8 = &ccm1q_ref_004b1738;
  else
    ccm1q_ref_004b18e8 = &ccm1q_ref_004b1720;
  if ( mode )
    ccm1q_ref_004b18fc = &ccm1q_ref_004b1768;
  else
    ccm1q_ref_004b18fc = &ccm1q_ref_004b1798;
  if ( mode )
    ccm1q_ref_004b1900 = &ccm1q_ref_004b1768;
  else
    ccm1q_ref_004b1900 = &ccm1q_ref_004b17b0;
  if ( mode )
    ccm1q_ref_004b1914 = &ccm1q_ref_004b1768;
  else
    ccm1q_ref_004b1914 = &ccm1q_ref_004b1828;
  if ( mode )
    ccm1q_ref_004b1918 = &ccm1q_ref_004b1768;
  else
    ccm1q_ref_004b1918 = &ccm1q_ref_004b1840;
  if ( mode )
    ccm1q_ref_004b191c = &ccm1q_ref_004b1768;
  else
    ccm1q_ref_004b191c = &ccm1q_ref_004b1858;
  if ( mode )
    ccm1q_ref_004b1920 = &ccm1q_ref_004b1768;
  else
    ccm1q_ref_004b1920 = &ccm1q_ref_004b1870;
}

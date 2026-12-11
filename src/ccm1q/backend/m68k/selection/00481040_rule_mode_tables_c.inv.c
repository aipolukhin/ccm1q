/* Inverse of rule_mode_tables_c (00481040), from its code: each of its 7 rule table pointers is set to
   its first table for a nonzero mode, its second for 0.  So the pointers give the mode's
   class: 1 (any nonzero mode) when all hold their first tables, 0 when all their second,
   -1 when neither (no mode gives them).  The pointers' earlier values are overwritten
   (any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *slot_004b18e8 __asm__("PTR_DAT_004b18e8");
extern char t_004b1738 __asm__("DAT_004b1738");
extern char t_004b1720 __asm__("DAT_004b1720");
extern void *slot_004b18fc __asm__("PTR_DAT_004b18fc");
extern char t_004b1768 __asm__("DAT_004b1768");
extern char t_004b1798 __asm__("DAT_004b1798");
extern void *slot_004b1900 __asm__("PTR_DAT_004b1900");
extern char t_004b17b0 __asm__("DAT_004b17b0");
extern void *slot_004b1914 __asm__("PTR_DAT_004b1914");
extern char t_004b1828 __asm__("DAT_004b1828");
extern void *slot_004b1918 __asm__("PTR_DAT_004b1918");
extern char t_004b1840 __asm__("DAT_004b1840");
extern void *slot_004b191c __asm__("PTR_DAT_004b191c");
extern char t_004b1858 __asm__("DAT_004b1858");
extern void *slot_004b1920 __asm__("PTR_DAT_004b1920");
extern char t_004b1870 __asm__("DAT_004b1870");

int inv_rule_mode_tables_c(void)
{
  static void **const slots[7] = {&slot_004b18e8, &slot_004b18fc, &slot_004b1900, &slot_004b1914, &slot_004b1918, &slot_004b191c, &slot_004b1920};
  static void *const first[7] = {&t_004b1738, &t_004b1768, &t_004b1768, &t_004b1768, &t_004b1768, &t_004b1768, &t_004b1768};
  static void *const second[7] = {&t_004b1720, &t_004b1798, &t_004b17b0, &t_004b1828, &t_004b1840, &t_004b1858, &t_004b1870};
  int k, all_first = 1, all_second = 1;
  for ( k = 0; k < 7; ++k )
    all_first &= *slots[k] == first[k], all_second &= *slots[k] == second[k];
  return all_first ? 1 : all_second ? 0 : -1;
}

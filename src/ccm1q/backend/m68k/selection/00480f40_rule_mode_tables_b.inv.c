/* Inverse of rule_mode_tables_b (00480f40), from its code: each of its 7 rule table pointers is set to
   its first table for a nonzero mode, its second for 0.  So the pointers give the mode's
   class: 1 (any nonzero mode) when all hold their first tables, 0 when all their second,
   -1 when neither (no mode gives them).  The pointers' earlier values are overwritten
   (any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *slot_004b16d0 __asm__("PTR_DAT_004b16d0");
extern char t_004b1520 __asm__("DAT_004b1520");
extern char t_004b1508 __asm__("DAT_004b1508");
extern void *slot_004b16e4 __asm__("PTR_DAT_004b16e4");
extern char t_004b1550 __asm__("DAT_004b1550");
extern char t_004b1580 __asm__("DAT_004b1580");
extern void *slot_004b16e8 __asm__("PTR_DAT_004b16e8");
extern char t_004b1598 __asm__("DAT_004b1598");
extern void *slot_004b16fc __asm__("PTR_DAT_004b16fc");
extern char t_004b1610 __asm__("DAT_004b1610");
extern void *slot_004b1700 __asm__("PTR_DAT_004b1700");
extern char t_004b1628 __asm__("DAT_004b1628");
extern void *slot_004b1704 __asm__("PTR_DAT_004b1704");
extern char t_004b1640 __asm__("DAT_004b1640");
extern void *slot_004b1708 __asm__("PTR_DAT_004b1708");
extern char t_004b1658 __asm__("DAT_004b1658");

int inv_rule_mode_tables_b(void)
{
  static void **const slots[7] = {&slot_004b16d0, &slot_004b16e4, &slot_004b16e8, &slot_004b16fc, &slot_004b1700, &slot_004b1704, &slot_004b1708};
  static void *const first[7] = {&t_004b1520, &t_004b1550, &t_004b1550, &t_004b1550, &t_004b1550, &t_004b1550, &t_004b1550};
  static void *const second[7] = {&t_004b1508, &t_004b1580, &t_004b1598, &t_004b1610, &t_004b1628, &t_004b1640, &t_004b1658};
  int k, all_first = 1, all_second = 1;
  for ( k = 0; k < 7; ++k )
    all_first &= *slots[k] == first[k], all_second &= *slots[k] == second[k];
  return all_first ? 1 : all_second ? 0 : -1;
}

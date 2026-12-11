/* Inverse of rule_mode_tables_e (004813d7), from its code: each of its 3 rule table pointers is set to
   its first table for a nonzero mode, its second for 0.  So the pointers give the mode's
   class: 1 (any nonzero mode) when all hold their first tables, 0 when all their second,
   -1 when neither (no mode gives them).  The pointers' earlier values are overwritten
   (any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *slot_004b38e8 __asm__("PTR_DAT_004b38e8");
extern char t_004b3af0 __asm__("DAT_004b3af0");
extern char t_004b34c8 __asm__("DAT_004b34c8");
extern void *slot_004b38f8 __asm__("PTR_DAT_004b38f8");
extern char t_004b3b08 __asm__("DAT_004b3b08");
extern char t_004b3528 __asm__("DAT_004b3528");
extern void *slot_004b3914 __asm__("PTR_DAT_004b3914");
extern char t_004b3b20 __asm__("DAT_004b3b20");
extern char t_004b35d0 __asm__("DAT_004b35d0");

int inv_rule_mode_tables_e(void)
{
  static void **const slots[3] = {&slot_004b38e8, &slot_004b38f8, &slot_004b3914};
  static void *const first[3] = {&t_004b3af0, &t_004b3b08, &t_004b3b20};
  static void *const second[3] = {&t_004b34c8, &t_004b3528, &t_004b35d0};
  int k, all_first = 1, all_second = 1;
  for ( k = 0; k < 3; ++k )
    all_first &= *slots[k] == first[k], all_second &= *slots[k] == second[k];
  return all_first ? 1 : all_second ? 0 : -1;
}

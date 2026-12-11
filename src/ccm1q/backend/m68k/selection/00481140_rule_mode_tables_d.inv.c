/* Inverse of rule_mode_tables_d (00481140), from its code: each of its 6 rule table pointers is set to
   its first table for a nonzero mode, its second for 0.  So the pointers give the mode's
   class: 1 (any nonzero mode) when all hold their first tables, 0 when all their second,
   -1 when neither (no mode gives them).  The pointers' earlier values are overwritten
   (any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *slot_004b1ac8 __asm__("PTR_DAT_004b1ac8");
extern char t_004b1968 __asm__("DAT_004b1968");
extern char t_004b1998 __asm__("DAT_004b1998");
extern void *slot_004b1acc __asm__("PTR_DAT_004b1acc");
extern char t_004b19b0 __asm__("DAT_004b19b0");
extern void *slot_004b1adc __asm__("PTR_DAT_004b1adc");
extern char t_004b1a10 __asm__("DAT_004b1a10");
extern void *slot_004b1ae0 __asm__("PTR_DAT_004b1ae0");
extern char t_004b1a28 __asm__("DAT_004b1a28");
extern void *slot_004b1ae4 __asm__("PTR_DAT_004b1ae4");
extern char t_004b1a40 __asm__("DAT_004b1a40");
extern void *slot_004b1ae8 __asm__("PTR_DAT_004b1ae8");
extern char t_004b1a58 __asm__("DAT_004b1a58");

int inv_rule_mode_tables_d(void)
{
  static void **const slots[6] = {&slot_004b1ac8, &slot_004b1acc, &slot_004b1adc, &slot_004b1ae0, &slot_004b1ae4, &slot_004b1ae8};
  static void *const first[6] = {&t_004b1968, &t_004b1968, &t_004b1968, &t_004b1968, &t_004b1968, &t_004b1968};
  static void *const second[6] = {&t_004b1998, &t_004b19b0, &t_004b1a10, &t_004b1a28, &t_004b1a40, &t_004b1a58};
  int k, all_first = 1, all_second = 1;
  for ( k = 0; k < 6; ++k )
    all_first &= *slots[k] == first[k], all_second &= *slots[k] == second[k];
  return all_first ? 1 : all_second ? 0 : -1;
}

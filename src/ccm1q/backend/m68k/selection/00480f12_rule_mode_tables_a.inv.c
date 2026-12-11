/* Inverse of rule_mode_tables_a (00480f12), from its code: each of its 1 rule table pointers is set to
   its first table for a nonzero mode, its second for 0.  So the pointers give the mode's
   class: 1 (any nonzero mode) when all hold their first tables, 0 when all their second,
   -1 when neither (no mode gives them).  The pointers' earlier values are overwritten
   (any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *slot_004b0478 __asm__("PTR_DAT_004b0478");
extern char t_004b0310 __asm__("DAT_004b0310");

int inv_rule_mode_tables_a(void)
{
  static void **const slots[1] = {&slot_004b0478};
  static void *const first[1] = {0};
  static void *const second[1] = {&t_004b0310};
  int k, all_first = 1, all_second = 1;
  for ( k = 0; k < 1; ++k )
    all_first &= *slots[k] == first[k], all_second &= *slots[k] == second[k];
  return all_first ? 1 : all_second ? 0 : -1;
}

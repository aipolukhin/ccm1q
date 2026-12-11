/* Inverse of select_fpu_extend_rules (00480e99), from its code: the extend_in_place_rules slots
   set: extend_in_place_rules_14 = fpu_extend_in_place_double_rule's address;
   extend_in_place_rules_15 = fpu_extend_in_place_float_rule's address. So the slots before are
   lost (any); the ones now are those (inv_select_fpu_extend_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *extend_in_place_rules_14_inv __asm__("DAT_004b1da8");
extern unsigned char fpu_extend_in_place_double_rule_inv __asm__("DAT_004b1dd0");
extern unsigned char *extend_in_place_rules_15_inv __asm__("DAT_004b1dac");
extern unsigned char fpu_extend_in_place_float_rule_inv __asm__("DAT_004b1de8");
int inv_select_fpu_extend_rules_holds(void)
{
  return extend_in_place_rules_14_inv == &fpu_extend_in_place_double_rule_inv
         && extend_in_place_rules_15_inv == &fpu_extend_in_place_float_rule_inv;
}

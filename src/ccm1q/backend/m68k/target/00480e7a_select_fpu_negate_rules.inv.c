/* Inverse of select_fpu_negate_rules (00480e7a), from its code: the neg_in_place_rules slots set:
   neg_in_place_rules_3 = fneg_x_neg_in_place_rule's address; neg_in_place_rules_4 = 0. So the
   slots before are lost (any); the ones now are those (inv_select_fpu_negate_rules_holds: 1 when
   so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *neg_in_place_rules_3_inv __asm__("PTR_DAT_004b1b9c");
extern unsigned char fneg_x_neg_in_place_rule_inv __asm__("DAT_004b1bb0");
extern unsigned char *neg_in_place_rules_4_inv __asm__("PTR_DAT_004b1ba0");
int inv_select_fpu_negate_rules_holds(void)
{
  return neg_in_place_rules_3_inv == &fneg_x_neg_in_place_rule_inv
         && neg_in_place_rules_4_inv == 0;
}

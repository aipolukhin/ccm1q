/* Inverse of select_fpu_multiply_rules (00480e14), from its code: the mul_assign_rules slots set:
   mul_assign_rules_4 = fmul_x_mul_assign_rule's address; mul_assign_rules_5 =
   fmul_s_immediate_mul_assign_rule's address; mul_assign_rules_6 = fmul_s_mul_assign_rule's
   address; mul_assign_rules_7 = fmul_d_mul_assign_rule's address. So the slots before are lost
   (any); the ones now are those (inv_select_fpu_multiply_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *mul_assign_rules_4_inv __asm__("PTR_DAT_004b0f00");
extern unsigned char fmul_x_mul_assign_rule_inv __asm__("DAT_004b0f30");
extern unsigned char *mul_assign_rules_5_inv __asm__("PTR_DAT_004b0f04");
extern unsigned char fmul_s_immediate_mul_assign_rule_inv __asm__("DAT_004b0f48");
extern unsigned char *mul_assign_rules_6_inv __asm__("DAT_004b0f08");
extern unsigned char fmul_s_mul_assign_rule_inv __asm__("DAT_004b0f60");
extern unsigned char *mul_assign_rules_7_inv __asm__("DAT_004b0f0c");
extern unsigned char fmul_d_mul_assign_rule_inv __asm__("DAT_004b0f78");
int inv_select_fpu_multiply_rules_holds(void)
{
  return mul_assign_rules_4_inv == &fmul_x_mul_assign_rule_inv
         && mul_assign_rules_5_inv == &fmul_s_immediate_mul_assign_rule_inv
         && mul_assign_rules_6_inv == &fmul_s_mul_assign_rule_inv
         && mul_assign_rules_7_inv == &fmul_d_mul_assign_rule_inv;
}

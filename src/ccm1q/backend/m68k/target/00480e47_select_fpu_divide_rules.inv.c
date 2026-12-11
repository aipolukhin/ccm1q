/* Inverse of select_fpu_divide_rules (00480e47), from its code: the div_assign_rules slots set:
   div_assign_rules_6 = fdiv_x_div_assign_rule's address; div_assign_rules_7 =
   fdiv_s_immediate_div_assign_rule's address; div_assign_rules_8 = fdiv_s_div_assign_rule's
   address; div_assign_rules_9 = fdiv_d_div_assign_rule's address. So the slots before are lost
   (any); the ones now are those (inv_select_fpu_divide_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *div_assign_rules_6_inv __asm__("PTR_DAT_004b1068");
extern unsigned char fdiv_x_div_assign_rule_inv __asm__("DAT_004b10c8");
extern unsigned char *div_assign_rules_7_inv __asm__("PTR_DAT_004b106c");
extern unsigned char fdiv_s_immediate_div_assign_rule_inv __asm__("DAT_004b10e0");
extern unsigned char *div_assign_rules_8_inv __asm__("DAT_004b1070");
extern unsigned char fdiv_s_div_assign_rule_inv __asm__("DAT_004b10f8");
extern unsigned char *div_assign_rules_9_inv __asm__("DAT_004b1074");
extern unsigned char fdiv_d_div_assign_rule_inv __asm__("DAT_004b1110");
int inv_select_fpu_divide_rules_holds(void)
{
  return div_assign_rules_6_inv == &fdiv_x_div_assign_rule_inv
         && div_assign_rules_7_inv == &fdiv_s_immediate_div_assign_rule_inv
         && div_assign_rules_8_inv == &fdiv_s_div_assign_rule_inv
         && div_assign_rules_9_inv == &fdiv_d_div_assign_rule_inv;
}

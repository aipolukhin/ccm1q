/* Inverse of select_fpu_add_rules (00480d5d), from its code: the add_assign_rules slots set:
   add_assign_rules_27 = fadd_x_add_assign_rule's address; add_assign_rules_28 =
   fadd_s_immediate_add_assign_rule's address; add_assign_rules_29 = fadd_s_add_assign_rule's
   address; add_assign_rules_30 = fadd_d_add_assign_rule's address. So the slots before are lost
   (any); the ones now are those (inv_select_fpu_add_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *add_assign_rules_27_inv __asm__("PTR_DAT_004b07d4");
extern unsigned char fadd_x_add_assign_rule_inv __asm__("DAT_004b07e8");
extern unsigned char *add_assign_rules_28_inv __asm__("PTR_DAT_004b07d8");
extern unsigned char fadd_s_immediate_add_assign_rule_inv __asm__("DAT_004b0800");
extern unsigned char *add_assign_rules_29_inv __asm__("DAT_004b07dc");
extern unsigned char fadd_s_add_assign_rule_inv __asm__("DAT_004b0818");
extern unsigned char *add_assign_rules_30_inv __asm__("DAT_004b07e0");
extern unsigned char fadd_d_add_assign_rule_inv __asm__("DAT_004b0830");
int inv_select_fpu_add_rules_holds(void)
{
  return add_assign_rules_27_inv == &fadd_x_add_assign_rule_inv
         && add_assign_rules_28_inv == &fadd_s_immediate_add_assign_rule_inv
         && add_assign_rules_29_inv == &fadd_s_add_assign_rule_inv
         && add_assign_rules_30_inv == &fadd_d_add_assign_rule_inv;
}

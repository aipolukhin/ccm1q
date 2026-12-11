/* Inverse of select_fpu_subtract_rules (00480d90), from its code: the sub_assign_rules slots set:
   sub_assign_rules_27 = fsub_x_sub_assign_rule's address; sub_assign_rules_28 =
   fsub_s_immediate_sub_assign_rule's address; sub_assign_rules_29 = fsub_s_sub_assign_rule's
   address; sub_assign_rules_30 = fsub_d_sub_assign_rule's address. So the slots before are lost
   (any); the ones now are those (inv_select_fpu_subtract_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *sub_assign_rules_27_inv __asm__("PTR_DAT_004b0b6c");
extern unsigned char fsub_x_sub_assign_rule_inv __asm__("DAT_004b0b80");
extern unsigned char *sub_assign_rules_28_inv __asm__("PTR_DAT_004b0b70");
extern unsigned char fsub_s_immediate_sub_assign_rule_inv __asm__("DAT_004b0b98");
extern unsigned char *sub_assign_rules_29_inv __asm__("DAT_004b0b74");
extern unsigned char fsub_s_sub_assign_rule_inv __asm__("DAT_004b0bb0");
extern unsigned char *sub_assign_rules_30_inv __asm__("DAT_004b0b78");
extern unsigned char fsub_d_sub_assign_rule_inv __asm__("DAT_004b0bc8");
int inv_select_fpu_subtract_rules_holds(void)
{
  return sub_assign_rules_27_inv == &fsub_x_sub_assign_rule_inv
         && sub_assign_rules_28_inv == &fsub_s_immediate_sub_assign_rule_inv
         && sub_assign_rules_29_inv == &fsub_s_sub_assign_rule_inv
         && sub_assign_rules_30_inv == &fsub_d_sub_assign_rule_inv;
}

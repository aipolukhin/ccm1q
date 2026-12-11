/* Inverse of select_fpu_compare_rules (00480dc3), from its code: the test_value_rules slots set:
   test_value_rules_14 = ftst_x_test_value_rule's address; test_value_rules_15 =
   ftst_s_test_value_rule's address; test_value_rules_16 = ftst_d_test_value_rule's address;
   test_value_rules_17 = fcmp_x_test_value_rule's address; test_value_rules_18 =
   fcmp_s_immediate_test_value_rule's address; test_value_rules_19 = fcmp_s_test_value_rule's
   address; test_value_rules_20 = fcmp_d_test_value_rule's address. So the slots before are lost
   (any); the ones now are those (inv_select_fpu_compare_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *test_value_rules_14_inv __asm__("PTR_DAT_004b0d98");
extern unsigned char ftst_x_test_value_rule_inv __asm__("DAT_004b0db8");
extern unsigned char *test_value_rules_15_inv __asm__("PTR_DAT_004b0d9c");
extern unsigned char ftst_s_test_value_rule_inv __asm__("DAT_004b0dd0");
extern unsigned char *test_value_rules_16_inv __asm__("DAT_004b0da0");
extern unsigned char ftst_d_test_value_rule_inv __asm__("DAT_004b0de8");
extern unsigned char *test_value_rules_17_inv __asm__("DAT_004b0da4");
extern unsigned char fcmp_x_test_value_rule_inv __asm__("DAT_004b0e00");
extern unsigned char *test_value_rules_18_inv __asm__("DAT_004b0da8");
extern unsigned char fcmp_s_immediate_test_value_rule_inv __asm__("DAT_004b0e18");
extern unsigned char *test_value_rules_19_inv __asm__("DAT_004b0dac");
extern unsigned char fcmp_s_test_value_rule_inv __asm__("DAT_004b0e30");
extern unsigned char *test_value_rules_20_inv __asm__("DAT_004b0db0");
extern unsigned char fcmp_d_test_value_rule_inv __asm__("DAT_004b0e48");
int inv_select_fpu_compare_rules_holds(void)
{
  return test_value_rules_14_inv == &ftst_x_test_value_rule_inv
         && test_value_rules_15_inv == &ftst_s_test_value_rule_inv
         && test_value_rules_16_inv == &ftst_d_test_value_rule_inv
         && test_value_rules_17_inv == &fcmp_x_test_value_rule_inv
         && test_value_rules_18_inv == &fcmp_s_immediate_test_value_rule_inv
         && test_value_rules_19_inv == &fcmp_s_test_value_rule_inv
         && test_value_rules_20_inv == &fcmp_d_test_value_rule_inv;
}

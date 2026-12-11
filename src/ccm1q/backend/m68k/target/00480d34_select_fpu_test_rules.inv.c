/* Inverse of select_fpu_test_rules (00480d34), from its code: the test_rules slots set:
   test_rules_6 = ftst_s_test_rule's address; test_rules_7 = ftst_d_test_rule's address;
   test_rules_8 = ftst_x_test_rule's address. So the slots before are lost (any); the ones now are
   those (inv_select_fpu_test_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *test_rules_6_inv __asm__("PTR_DAT_004b0240");
extern unsigned char ftst_s_test_rule_inv __asm__("DAT_004b0280");
extern unsigned char *test_rules_7_inv __asm__("PTR_DAT_004b0244");
extern unsigned char ftst_d_test_rule_inv __asm__("DAT_004b0298");
extern unsigned char *test_rules_8_inv __asm__("DAT_004b0248");
extern unsigned char ftst_x_test_rule_inv __asm__("DAT_004b0268");
int inv_select_fpu_test_rules_holds(void)
{
  return test_rules_6_inv == &ftst_s_test_rule_inv
         && test_rules_7_inv == &ftst_d_test_rule_inv
         && test_rules_8_inv == &ftst_x_test_rule_inv;
}

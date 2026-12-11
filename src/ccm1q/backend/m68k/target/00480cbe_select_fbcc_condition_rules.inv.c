/* Inverse of select_fbcc_condition_rules (00480cbe), from its code: the fpu_condition_value_rules
   slots set: fpu_condition_value_rules = fbcc_byte_condition_value_rule's address;
   fpu_condition_value_rules_1 = fbcc_word_condition_value_rule's address;
   fpu_condition_value_rules_2 = fbcc_long_condition_value_rule's address. So the slots before
   are lost (any); the ones now are those (inv_select_fbcc_condition_rules_holds: 1 when so, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *fpu_condition_value_rules_inv __asm__("PTR_DAT_004b2450");
extern unsigned char fbcc_byte_condition_value_rule_inv __asm__("DAT_004b2408");
extern unsigned char *fpu_condition_value_rules_1_inv __asm__("PTR_DAT_004b2454");
extern unsigned char fbcc_word_condition_value_rule_inv __asm__("DAT_004b2420");
extern unsigned char *fpu_condition_value_rules_2_inv __asm__("PTR_DAT_004b2458");
extern unsigned char fbcc_long_condition_value_rule_inv __asm__("DAT_004b2438");
int inv_select_fbcc_condition_rules_holds(void)
{
  return fpu_condition_value_rules_inv == &fbcc_byte_condition_value_rule_inv
         && fpu_condition_value_rules_1_inv == &fbcc_word_condition_value_rule_inv
         && fpu_condition_value_rules_2_inv == &fbcc_long_condition_value_rule_inv;
}

/* Inverse of select_fpu_push_rules (00480eb8), from its code: the push_rules slots set:
   push_rules_27 = fmove_s_push_rule's address; push_rules_28 = fmove_d_push_rule's address. So the
   slots before are lost (any); the ones now are those (inv_select_fpu_push_rules_holds: 1 when so,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *push_rules_27_inv __asm__("DAT_004b2314");
extern unsigned char fmove_s_push_rule_inv __asm__("DAT_004b2320");
extern unsigned char *push_rules_28_inv __asm__("DAT_004b2318");
extern unsigned char fmove_d_push_rule_inv __asm__("DAT_004b2338");
int inv_select_fpu_push_rules_holds(void)
{
  return push_rules_27_inv == &fmove_s_push_rule_inv
         && push_rules_28_inv == &fmove_d_push_rule_inv;
}

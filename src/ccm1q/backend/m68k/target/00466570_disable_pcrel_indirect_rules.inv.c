/* Inverse of disable_pcrel_indirect_rules (00466570), from its code: indirect_operand_rules_5
   and indirect_operand_rules_b_5 (the PC-relative symbol rule, each list's last) set to 0.
   So the slots before are lost (any); now both are 0
   (inv_disable_pcrel_indirect_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *indirect_operand_rules_5_inv __asm__("PTR_DAT_004aacdc");
extern unsigned char *indirect_operand_rules_b_5_inv __asm__("PTR_DAT_004aacfc");
int inv_disable_pcrel_indirect_rules_holds(void)
{
  return !indirect_operand_rules_5_inv && !indirect_operand_rules_b_5_inv;
}

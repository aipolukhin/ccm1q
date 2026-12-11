/* Inverse of disable_pcrel_value_rules (0046658f), from its code: transparent_value_rules_3 and
   transparent_long_value_rules_3 (the PC-relative symbol rules, each list's last) set to 0.
   So the slots before are lost (any; the build's tables hold the PC-relative rules there);
   now both are 0 (inv_disable_pcrel_value_rules_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char *transparent_value_rules_3_inv __asm__("PTR_DAT_004ab3c4");
extern unsigned char *transparent_long_value_rules_3_inv __asm__("PTR_DAT_004ab3dc");
int inv_disable_pcrel_value_rules_holds(void)
{
  return !transparent_value_rules_3_inv && !transparent_long_value_rules_3_inv;
}

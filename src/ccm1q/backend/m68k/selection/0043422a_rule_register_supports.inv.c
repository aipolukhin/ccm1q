/* Inverse of rule_register_supports (0043422a), from its code: 1 when a rule of
   register_rules has the wanted register (any when negative) and the type class's bit.
   So 1 has the classes of the union of those rules' masks (bits), 0 the others. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char **register_rules_supports __asm__("DAT_004bc610");

unsigned int inv_rule_register_supports(int wanted)
{
  unsigned char **rule;
  unsigned int classes = 0;
  for ( rule = &register_rules_supports; *rule; ++rule )
    if ( wanted < 0 || (*rule)[6] == wanted )
      classes |= *(unsigned int *)*rule;
  return classes;
}

/* Inverse of condition_rule_list (004704e2), from its code: from class 13 the list at
   004b2450, below it 004b2398.  So a list gives the classes [*low, *high]; 0 for none. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char condition_rules_wide __asm__("PTR_DAT_004b2450");
extern char condition_rules_narrow __asm__("PTR_DAT_004b2398");

int inv_condition_rule_list(const void *list, int *low, int *high)
{
  if ( list == &condition_rules_wide )
    return *low = 13, *high = 0x7fffffff, 1;
  if ( list == &condition_rules_narrow )
    return *low = (int)0x80000000u, *high = 12, 1;
  return 0;
}

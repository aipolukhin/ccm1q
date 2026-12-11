/* Inverse of current_or_listed_86c0 (004574c5), from its code: the block is DAT_004b874c, or its list (+0x88)
   holds DAT_004b86c0 (list_contains).  So the value is read by the same test
   (inv_current_or_listed_86c0_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_current_or_listed_86c0 __asm__("DAT_004b874c");
extern unsigned int *listed_current_or_listed_86c0 __asm__("DAT_004b86c0");

int inv_current_or_listed_86c0_holds(const unsigned int *block, int value)
{
  return (current_current_or_listed_86c0 == block || inv_list_contains_holds(listed_current_or_listed_86c0, block, 1) == 1) == (value != 0);
}

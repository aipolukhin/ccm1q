/* Inverse of current_or_listed_8c20 (0046d5fd), from its code: the block is DAT_004b8c28, or its list (+0x88)
   holds DAT_004b8c20 (list_contains).  So the value is read by the same test
   (inv_current_or_listed_8c20_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_current_or_listed_8c20 __asm__("DAT_004b8c28");
extern unsigned int *listed_current_or_listed_8c20 __asm__("DAT_004b8c20");

int inv_current_or_listed_8c20_holds(const unsigned int *block, int value)
{
  return (current_current_or_listed_8c20 == block || inv_list_contains_holds(listed_current_or_listed_8c20, block, 1) == 1) == (value != 0);
}

/* Inverse of set_word_4b59c4 (00491c33), from its code: the halfword DAT_004b59c4 set to 1.
   So the halfword before is lost (any); the one now is 1 (inv_set_word_4b59c4_holds: 1
   when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short word_4b59c4_set __asm__("DAT_004b59c4");
int inv_set_word_4b59c4_holds(void)
{
  return word_4b59c4_set == 1;
}

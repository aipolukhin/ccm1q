/* Inverse of src_push (00419975), from its code: (two pushed already: the template error)
   the character put back on the pushback stack DAT_004b71c8 at its count DAT_004a29c4,
   the count one more, the value the character.  So the count before is the count now less
   one (now 1 or 2), the stack's word there the character and the value
   (inv_src_push: 1 with *count_before, 0 when they cannot be the call's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int pushback_count_src __asm__("DAT_004a29c4");
extern int pushback_stack_src[2] __asm__("DAT_004b71c8");
int inv_src_push(int character, int value, int *count_before)
{
  if ( pushback_count_src < 1 || pushback_count_src > 2 || pushback_stack_src[pushback_count_src - 1] != character || value != character )
    return 0;
  *count_before = pushback_count_src - 1;
  return 1;
}

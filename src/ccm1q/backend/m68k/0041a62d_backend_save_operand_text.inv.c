/* Inverse of backend_save_operand_text (0041a62d), from its code: the text copied after a
   tag byte into the first free (tag 0) of ten 50-byte slots (tag 1) when it fits and one
   is free, else into a malloc'd block (tag 2); the copy its value.  So the text is the
   copy; a slot copy says the slots before it were in use and it was free (its index), a
   block that no slot fit (*slot -1). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char operand_text_slots_inverse[500] __asm__("DAT_004b71d8");

int inv_backend_save_operand_text(const char *copy, const char **text, int *slot)
{
  long offset = copy - 1 - operand_text_slots_inverse;
  *text = copy, *slot = -1;
  if ( copy[-1] == 1 && offset >= 0 && offset < 500 && offset % 50 == 0 )
  {
    int k;
    for ( k = 0; k < offset / 50; ++k )
      if ( !operand_text_slots_inverse[50 * k] )
        return 0;   /* (an earlier slot free: it would have gone there) */
    *slot = (int)(offset / 50);
    return strlen(copy) + 2 <= 50;
  }
  return copy[-1] == 2;
}

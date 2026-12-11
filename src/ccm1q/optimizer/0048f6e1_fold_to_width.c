/* 0048f6e1 fold_to_width (READ: a value masked to a bit width, sign-extended when signed is requested and the sign bit is set) */
#include "ccm1q_raw.h"
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int sign_bit_masks[34] __asm__("DAT_004b54c8");
unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");

unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested)
{
  if ( signed_requested && (sign_bit_masks[bit_width] & value_word) != 0 )
    return value_word | ~low_bit_masks[bit_width];
  else
    return value_word & low_bit_masks[bit_width];
}

#include "compiler_abi.h"
extern int low_bit_masks[34];
extern int sign_bit_masks[34];
unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);

unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested)
{
  if ( signed_requested && (sign_bit_masks[bit_width] & value_word) != 0 )
    return value_word | ~low_bit_masks[bit_width];
  else
    return value_word & low_bit_masks[bit_width];
}

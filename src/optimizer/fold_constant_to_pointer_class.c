#include "compiler_abi.h"
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class);

unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class)
{
  unsigned int result;
  int class_bytes;

  class_bytes = 4;
  if ( target_type_class == 10 || target_type_class == 20 )
    class_bytes = 2;
  result = fold_to_width(*constant_word, 8 * class_bytes, 0);
  *constant_word = result;
  return result;
}

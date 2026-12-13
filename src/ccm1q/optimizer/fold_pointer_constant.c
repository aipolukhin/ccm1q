#include "compiler_abi.h"
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size);

unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size)
{
  unsigned int result;
  int class_bytes;

  class_bytes = 4;
  if ( source_type_class == 10 || source_type_class == 20 )
    class_bytes = 2;
  *constant_word = fold_to_width(*constant_word, 8 * class_bytes, 0);
  result = fold_to_width(*constant_word, 8 * target_size, 0);
  *constant_word = result;
  return result;
}

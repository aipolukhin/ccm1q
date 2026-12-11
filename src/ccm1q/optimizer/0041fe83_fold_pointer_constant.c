/* 0041fe83 fold_pointer_constant (READ: backend_convert_expression_type/constant_is_nonzero: a constant folded unsigned to its class width (2 for classes 10, 20, else 4 bytes), then to the target size) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size) __asm__("FUN_0041fe83");

unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size)
{
  unsigned int result; // eax
  int class_bytes; // [esp+Ch] [ebp-4h]

  class_bytes = 4;
  if ( source_type_class == 10 || source_type_class == 20 )
    class_bytes = 2;
  *constant_word = fold_to_width(*constant_word, 8 * class_bytes, 0);
  result = fold_to_width(*constant_word, 8 * target_size, 0);
  *constant_word = result;
  return result;
}

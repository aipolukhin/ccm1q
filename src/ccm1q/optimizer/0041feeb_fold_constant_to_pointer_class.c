/* 0041feeb fold_constant_to_pointer_class (READ: backend_convert_expression_type: a constant folded unsigned to its class width) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class) __asm__("FUN_0041feeb");

unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class)
{
  unsigned int result; // eax
  int class_bytes; // [esp+Ch] [ebp-4h]

  class_bytes = 4;
  if ( target_type_class == 10 || target_type_class == 20 )
    class_bytes = 2;
  result = fold_to_width(*constant_word, 8 * class_bytes, 0);
  *constant_word = result;
  return result;
}

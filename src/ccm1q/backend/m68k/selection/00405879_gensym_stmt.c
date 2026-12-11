/* 00405879 gensym_stmt (READ: gensym with an 8 prefix (statement labels)) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
_BYTE *__cdecl gensym_stmt(unsigned int label_index) __asm__("FUN_00405879");

_BYTE *__cdecl gensym_stmt(unsigned int label_index)
{
  _BYTE *octal_digits; // eax

  octal_digits = gensym(label_index);
  *(octal_digits - 1) = '8';
  return octal_digits - 1;
}

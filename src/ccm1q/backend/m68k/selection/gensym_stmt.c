#include "compiler_abi.h"
extern unsigned char *__cdecl gensym(unsigned int);
unsigned char *__cdecl gensym_stmt(unsigned int label_index);

unsigned char *__cdecl gensym_stmt(unsigned int label_index)
{
  unsigned char *octal_digits;

  octal_digits = gensym(label_index);
  *(octal_digits - 1) = '8';
  return octal_digits - 1;
}

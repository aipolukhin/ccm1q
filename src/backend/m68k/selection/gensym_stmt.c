#include "compiler_abi.h"
extern unsigned char *gensym(unsigned int);
unsigned char *gensym_stmt(unsigned int label_index)
{
  unsigned char *octal_digits;

  octal_digits = gensym(label_index);
  *(octal_digits - 1) = '8';
  return octal_digits - 1;
}

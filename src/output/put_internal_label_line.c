#include "compiler_abi.h"

unsigned char *gensym(unsigned int);
int put_label_line(char *Buffer);
int put_internal_label_line(unsigned int number)
{
  char *digits;

  digits = gensym(number);
  return put_label_line(digits);
}

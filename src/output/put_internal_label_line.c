#include "compiler_abi.h"
extern unsigned char *__cdecl gensym(unsigned int);
extern int __cdecl put_label_line(char *Buffer);
int __cdecl put_internal_label_line(unsigned int number);

int __cdecl put_internal_label_line(unsigned int number)
{
  char *digits;

  digits = gensym(number);
  return put_label_line(digits);
}

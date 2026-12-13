#include "compiler_abi.h"
extern unsigned char *__cdecl gensym(unsigned int);
extern int __cdecl put_label(char *Buffer);
int __cdecl put_internal_label(unsigned int number);

int __cdecl put_internal_label(unsigned int number)
{
  char *name;

  name = gensym(number);
  return put_label(name);
}

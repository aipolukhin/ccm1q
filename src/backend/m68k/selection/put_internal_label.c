#include "compiler_abi.h"
extern unsigned char *gensym(unsigned int);
extern int put_label(char *Buffer);
int put_internal_label(unsigned int number)
{
  char *name;

  name = gensym(number);
  return put_label(name);
}

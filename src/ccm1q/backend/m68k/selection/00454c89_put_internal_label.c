/* 00454c89 put_internal_label (READ: _<octal>) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
int __cdecl put_internal_label(unsigned int number) __asm__("FUN_00454c89");

int __cdecl put_internal_label(unsigned int number)
{
  char *name; // eax

  name = gensym(number);
  return put_label(name);
}

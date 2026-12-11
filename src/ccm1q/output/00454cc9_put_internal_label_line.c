/* 00454cc9 put_internal_label_line (READ: _<octal> + newline) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern int __cdecl put_label_line(char *Buffer) __asm__("FUN_00454bfc");
int __cdecl put_internal_label_line(unsigned int number) __asm__("FUN_00454cc9");

int __cdecl put_internal_label_line(unsigned int number)
{
  char *digits; // eax

  digits = gensym(number);
  return put_label_line(digits);
}

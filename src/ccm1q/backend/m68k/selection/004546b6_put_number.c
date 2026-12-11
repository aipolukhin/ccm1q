/* 004546b6 put_number (READ: format_number (unsigned) to asm_output) */
#include "ccm1q_raw.h"
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl put_number(unsigned int number) __asm__("FUN_004546b6");

int __cdecl put_number(unsigned int number)
{
  char number_text[20]; // [esp+Ch] [ebp-14h] BYREF

  format_number(number_text, number, 0);
  lib_fputs(number_text, asm_output);
  return check_output_stream((int)asm_output);
}

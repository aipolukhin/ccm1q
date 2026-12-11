/* 004546f6 put_signed_number (READ: a signed number printed on the assembly stream (format_number, fputs)) */
#include "ccm1q_raw.h"
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl put_signed_number(unsigned int number) __asm__("FUN_004546f6");

int __cdecl put_signed_number(unsigned int number)
{
  char number_text[20]; // [esp+Ch] [ebp-14h] BYREF

  format_number(number_text, number, 1);
  lib_fputs(number_text, asm_output);
  return check_output_stream((int)asm_output);
}

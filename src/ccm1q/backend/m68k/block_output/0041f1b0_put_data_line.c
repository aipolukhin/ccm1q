/* 0041f1b0 put_data_line (READ: put_data_directive, the text, a newline) */
#include "ccm1q_raw.h"
extern int __cdecl put_data_directive(int) __asm__("FUN_0043e2d0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
int __cdecl put_data_line(char *data_text, int data_size) __asm__("FUN_0041f1b0");

int __cdecl put_data_line(char *data_text, int data_size)
{
  put_data_directive(data_size);
  lib_fputs(data_text, asm_output);
  return lib_fputc(10, asm_output);
}

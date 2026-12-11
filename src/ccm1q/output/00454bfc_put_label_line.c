/* 00454bfc put_label_line (READ: "_" + name + newline) */
#include "ccm1q_raw.h"
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl put_label_line(char *name) __asm__("FUN_00454bfc");

int __cdecl put_label_line(char *name)
{
  put_label(name);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  return check_output_stream((int)asm_output);
}

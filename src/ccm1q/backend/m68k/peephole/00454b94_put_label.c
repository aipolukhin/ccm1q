/* 00454b94 put_label (READ: "_" + name) */
#include "ccm1q_raw.h"
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl put_label(char *name) __asm__("FUN_00454b94");

int __cdecl put_label(char *name)
{
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(95, asm_output);
  else
    *asm_output->_ptr++ = 95;
  lib_fputs(name, asm_output);
  return check_output_stream((int)asm_output);
}

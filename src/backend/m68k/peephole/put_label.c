#include "compiler_abi.h"
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern int __cdecl check_output_stream(int);
int __cdecl put_label(char *name);

int __cdecl put_label(char *name)
{
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(95, asm_output);
  else
    *asm_output->_ptr++ = 95;
  lib_fputs(name, asm_output);
  return check_output_stream((int)asm_output);
}

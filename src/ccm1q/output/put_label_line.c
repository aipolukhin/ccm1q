#include "compiler_abi.h"
extern int __cdecl put_label(char *Buffer);
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl check_output_stream(int);
int __cdecl put_label_line(char *name);

int __cdecl put_label_line(char *name)
{
  put_label(name);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  return check_output_stream((int)asm_output);
}

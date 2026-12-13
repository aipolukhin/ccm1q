#include "compiler_abi.h"
extern int lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int lib_fputs(const char *Buffer, FILE *Stream);
extern int check_output_stream(int);
int put_label(char *name)
{
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(95, asm_output);
  else
    *asm_output->_ptr++ = 95;
  lib_fputs(name, asm_output);
  return check_output_stream((int)asm_output);
}

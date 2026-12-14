#include "compiler_abi.h"
#include "driver_streams.h"

int put_label(char *Buffer);
int lib_flsbuf(int Ch, FILE *File);
int check_output_stream(int);
int put_label_line(char *name)
{
  put_label(name);
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  return check_output_stream((int)asm_output);
}

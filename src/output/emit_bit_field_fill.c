#include "compiler_abi.h"
#include "driver_streams.h"

int put_data_directive(int);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char single_zero_fill_text[];
int lib_flsbuf(int Ch, FILE *File);
int put_number(signed int);
extern char repeated_zero_fill_suffix[];
int check_output_stream(int);
int emit_bit_field_fill(signed int fill_count)
{
  if ( fill_count )
  {
    if ( fill_count == 1 )
    {
      put_data_directive(1);
      lib_fputs(single_zero_fill_text, asm_output);
    }
    else
    {
      put_data_directive(1);
      if ( --asm_output->_cnt < 0 )
        lib_flsbuf(91, asm_output);
      else
        *asm_output->_ptr++ = 91;
      put_number(fill_count);
      lib_fputs(repeated_zero_fill_suffix, asm_output);
    }
  }
  return check_output_stream((int)asm_output);
}

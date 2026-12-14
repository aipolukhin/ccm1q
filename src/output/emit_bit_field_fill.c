#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char single_zero_fill_text[];
extern char repeated_zero_fill_suffix[];
void emit_bit_field_fill(unsigned int fill_count)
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
      stream_write_byte(asm_output, '[');
      put_number(fill_count);
      lib_fputs(repeated_zero_fill_suffix, asm_output);
    }
  }
  check_stream_error(asm_output);
}

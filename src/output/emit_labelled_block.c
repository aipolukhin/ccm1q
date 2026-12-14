#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
extern char block_alignment_digits[];
extern char *ds_b_directive;
void emit_labelled_block(const char *block_name, int alignment, unsigned int block_size)
{
  put_label(block_name);
  if ( alignment != 1 )
  {
    lib_fputs(align_directive_text, asm_output);
    stream_write_byte(asm_output, block_alignment_digits[alignment]);
    if ( block_size )
    {
      stream_write_byte(asm_output, '\n');
    }
  }
  if ( block_size )
  {
    lib_fputs(ds_b_directive, asm_output);
    put_number(block_size);
  }
  stream_write_byte(asm_output, '\n');
  check_stream_error(asm_output);
}

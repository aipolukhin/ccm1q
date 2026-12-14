#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"

void emit_data_word(int section, unsigned int data_value, int data_size)
{
  select_section(section);
  put_data_directive(data_size);
  if ( data_size == 1 )
    data_value = (unsigned char)data_value;
  if ( data_size == 2 )
    data_value = (unsigned short)data_value;
  put_number(data_value);
  stream_write_byte(asm_output, '\n');
}

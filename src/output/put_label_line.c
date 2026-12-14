#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"

void put_label_line(const char *name)
{
  put_label(name);
  stream_write_byte(asm_output, '\n');
  check_stream_error(asm_output);
}

#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"

int lib_fputs(const char *Buffer, FILE *Stream);
void put_label(const char *name)
{
  stream_write_byte(asm_output, '_');
  lib_fputs(name, asm_output);
  check_stream_error(asm_output);
}

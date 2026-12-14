#include "compiler_abi.h"
#include "driver_streams.h"

extern char peep_pending_label;
int lib_fputs(const char *Buffer, FILE *Stream);
int check_output_stream(int);
int peep_flush_pending_label(void)
{
  int result;

  result = peep_pending_label;
  if ( peep_pending_label )
  {
    lib_fputs(&peep_pending_label, asm_output);
    result = check_output_stream((int)asm_output);
    peep_pending_label = 0;
  }
  return result;
}

#include "compiler_abi.h"
#include "driver_streams.h"

extern char peep_pending_text;
int lib_fputs(const char *Buffer, FILE *Stream);
int check_output_stream(int);
int peep_flush_pending_text(void)
{
  int result;

  result = peep_pending_text;
  if ( peep_pending_text )
  {
    lib_fputs(&peep_pending_text, asm_output);
    result = check_output_stream((int)asm_output);
    peep_pending_text = 0;
  }
  return result;
}

#include "compiler_abi.h"
#include "assembly_output.h"
#include "driver_streams.h"

extern char peep_pending_text[];
int lib_fputs(const char *Buffer, FILE *Stream);
void peep_flush_pending_text(void)
{
  if (peep_pending_text[0]) {
    lib_fputs(peep_pending_text, asm_output);
    check_stream_error(asm_output);
    peep_pending_text[0] = 0;
  }
}

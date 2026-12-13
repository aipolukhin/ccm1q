#include "compiler_abi.h"
extern char peep_pending_label;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern FILE *asm_output;
extern int __cdecl check_output_stream(int);
int peep_flush_pending_label();

int peep_flush_pending_label()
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

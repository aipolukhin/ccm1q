#include "compiler_abi.h"
extern char peep_pending_text;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern FILE *asm_output;
extern int __cdecl check_output_stream(int);
int peep_flush_pending_text();

int peep_flush_pending_text()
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

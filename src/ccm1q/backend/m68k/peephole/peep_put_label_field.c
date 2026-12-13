#include "compiler_abi.h"
extern int __cdecl lib_fputc(int Character, FILE *Stream);
extern FILE *asm_output;
extern char peep_label_dangling;
int __cdecl peep_put_label_field(unsigned char *line);

int __cdecl peep_put_label_field(unsigned char *line)
{
  unsigned char *cursor;

  if ( peep_label_dangling )
  {
    lib_fputc(10, asm_output);
    peep_label_dangling = 0;
  }
  for ( cursor = line; *cursor != 9; ++cursor )
    lib_fputc((char)*cursor, asm_output);
  return *line && *line != 9;
}

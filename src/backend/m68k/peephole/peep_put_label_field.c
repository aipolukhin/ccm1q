#include "compiler_abi.h"
#include "peephole_state.h"
#include "driver_streams.h"

int lib_fputc(int Character, FILE *Stream);
extern char peep_label_dangling;
int peep_put_label_field(const char *line)
{
  const char *cursor;

  if ( peep_label_dangling )
  {
    lib_fputc('\n', asm_output);
    peep_label_dangling = 0;
  }
  for ( cursor = line; *cursor != '\t'; ++cursor )
    lib_fputc(*cursor, asm_output);
  return *line && *line != '\t';
}

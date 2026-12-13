#include "compiler_abi.h"

extern FILE *physical_source_stream;
extern int current_source_line;
extern int source_at_line_start;
int set_source_stream(FILE *stream, int first_line)
{
  int result;

  physical_source_stream = stream;
  result = first_line;
  current_source_line = first_line;
  if ( !first_line )
    current_source_line = 1;
  source_at_line_start = 1;
  return result;
}

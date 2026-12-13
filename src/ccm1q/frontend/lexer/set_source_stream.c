#include "compiler_abi.h"
extern FILE *physical_source_stream;
extern int ccm1q_ref_current_source_line_storage;
extern int source_at_line_start;
int __cdecl set_source_stream(FILE *stream, int first_line);

int __cdecl set_source_stream(FILE *stream, int first_line)
{
  int result;

  physical_source_stream = stream;
  result = first_line;
  ccm1q_ref_current_source_line_storage = first_line;
  if ( !first_line )
    ccm1q_ref_current_source_line_storage = 1;
  source_at_line_start = 1;
  return result;
}

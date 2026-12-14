#include "compiler_abi.h"
#include "driver_diagnostics.h"

extern char str_src_push[];
extern int source_position_depth;
extern int source_position_stack[2];
int src_push(int source_position)
{
  if ( source_position_depth == 2 )
    report_internal_error(str_src_push);
  source_position_stack[source_position_depth++] = source_position;
  return source_position;
}

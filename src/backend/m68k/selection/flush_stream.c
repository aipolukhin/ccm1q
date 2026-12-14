/* C runtime: fflush and its error hook */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

int lib_fflush(FILE *Stream);
int flush_stream(FILE *Stream)
{
  int result;

  result = lib_fflush(Stream);
  if ( result )
    return report_stream_failure();
  return result;
}

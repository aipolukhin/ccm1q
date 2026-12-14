#include "compiler_abi.h"
#include "driver_diagnostics.h"

int flush_stream(FILE *Stream);
void lib_clearerr(FILE *Stream);
int lib_fseek(FILE *Stream, int Offset, int Origin);
int stream_seek_checked(FILE *Stream, int Offset, int Origin)
{
  int result;

  flush_stream(Stream);
  lib_clearerr(Stream);
  result = lib_fseek(Stream, Offset, Origin);
  if ( result )
    return report_stream_failure();
  return result;
}

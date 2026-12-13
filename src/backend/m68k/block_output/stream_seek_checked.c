#include "compiler_abi.h"
extern int flush_stream(FILE *Stream);
extern void lib_clearerr(FILE *Stream);
extern int lib_fseek(FILE *Stream, int Offset, int Origin);
extern int report_stream_failure(void);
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

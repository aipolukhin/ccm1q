#include "compiler_abi.h"
extern void lib_clearerr(FILE *Stream);
extern int lib_fclose(FILE *Stream);
extern int report_stream_failure(void);
int stream_close_checked(FILE *Stream)
{
  int result;

  lib_clearerr(Stream);
  result = lib_fclose(Stream);
  if ( result )
    return report_stream_failure();
  return result;
}

/* C runtime: fflush and its error hook */
#include "compiler_abi.h"
extern int __cdecl lib_fflush(FILE *Stream);
extern int report_stream_failure(void);
int __cdecl flush_stream(FILE *Stream);

int __cdecl flush_stream(FILE *Stream)
{
  int result;

  result = lib_fflush(Stream);
  if ( result )
    return report_stream_failure();
  return result;
}

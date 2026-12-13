#include "compiler_abi.h"
extern int __cdecl lib_fflush(FILE *Stream);
extern FILE error_output_file;
extern int (*flush_stderr_hook)(void);
int flush_stderr();

int flush_stderr()
{
  int result;

  result = lib_fflush(&error_output_file);
  if ( flush_stderr_hook )
    return flush_stderr_hook();
  return result;
}

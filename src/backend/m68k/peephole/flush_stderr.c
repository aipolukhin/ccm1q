#include "compiler_abi.h"

int lib_fflush(FILE *Stream);
extern FILE error_output_file;
extern int (*flush_stderr_hook)(void);
int flush_stderr(void)
{
  int result;

  result = lib_fflush(&error_output_file);
  if ( flush_stderr_hook )
    return flush_stderr_hook();
  return result;
}

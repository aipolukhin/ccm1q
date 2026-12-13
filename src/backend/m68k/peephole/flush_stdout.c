#include "compiler_abi.h"
extern int __cdecl lib_fflush(FILE *Stream);
extern FILE debug_output_file;
extern int (*flush_stdout_hook)(void);
int flush_stdout();

int flush_stdout()
{
  int result;

  result = lib_fflush(&debug_output_file);
  if ( flush_stdout_hook )
    return flush_stdout_hook();
  return result;
}

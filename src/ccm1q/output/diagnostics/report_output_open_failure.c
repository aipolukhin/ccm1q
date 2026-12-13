#include "compiler_abi.h"
extern int error_count;
extern char __cdecl report_io_fatal(char *Source);
int __cdecl report_output_open_failure(char *output_name);

int __cdecl report_output_open_failure(char *output_name)
{
  error_count = 128;
  report_io_fatal(output_name);
  return 0;
}

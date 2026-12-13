#include "compiler_abi.h"
extern int error_count;
extern char report_io_fatal(char *Source);
int report_output_open_failure(char *output_name)
{
  error_count = 128;
  report_io_fatal(output_name);
  return 0;
}

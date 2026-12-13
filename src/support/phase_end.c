#include "compiler_abi.h"

int lib_printf(const char *format, ...);
int lib_fflush(FILE *stream);
extern FILE diagnostic_stdout;
long phase_clock(void);
long phase_elapsed_milliseconds(long start, long finish);
extern long phase_start_time;
int phase_end(void)
{
  long finish = phase_clock();
  long elapsed = phase_elapsed_milliseconds(phase_start_time, finish);
  lib_printf(" - took %lu milliseconds\n", (unsigned long)elapsed);
  return lib_fflush(&diagnostic_stdout);
}

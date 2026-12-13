#include "compiler_abi.h"

int lib_printf(const char *format, ...);
int lib_fflush(FILE *stream);
extern FILE diagnostic_stdout;
long phase_clock(void);
extern long phase_start_time;
long phase_begin(const char *format, const char *name)
{
  lib_printf(format, name);
  lib_fflush(&diagnostic_stdout);
  phase_start_time = phase_clock();
  return phase_start_time;
}

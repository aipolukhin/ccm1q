#include "compiler_abi.h"

int lib_printf(const char *format, ...);
int lib_fflush(FILE *stream);
extern FILE debug_output_file;
long phase_clock(void);
extern long phase_start_time;
long phase_begin(const char *format, const char *name)
{
  lib_printf(format, name);
  lib_fflush(&debug_output_file);
  phase_start_time = phase_clock();
  return phase_start_time;
}

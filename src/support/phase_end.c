#include "compiler_abi.h"

extern int __cdecl lib_printf(const char *format, ...);
extern int __cdecl lib_fflush(FILE *stream);
extern FILE diagnostic_stdout;
extern long __cdecl phase_clock(void);
extern long __cdecl phase_elapsed_milliseconds(long start, long finish);
extern long phase_start_time;
int __cdecl phase_end(void);

int __cdecl phase_end(void)
{
  long finish = phase_clock();
  long elapsed = phase_elapsed_milliseconds(phase_start_time, finish);
  lib_printf(" - took %lu milliseconds\n", (unsigned long)elapsed);
  return lib_fflush(&diagnostic_stdout);
}

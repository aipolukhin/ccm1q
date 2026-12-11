/* 0041bbae BINARY: report the elapsed milliseconds and flush the phase line. */
#include "ccm1q_raw.h"

extern int __cdecl lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
extern FILE diagnostic_stdout __asm__("DAT_004b60a0");
extern long __cdecl phase_clock(void) __asm__("FUN_0041bb30");
extern long __cdecl phase_elapsed_milliseconds(long start, long finish) __asm__("FUN_0041bb4e");
extern long phase_start_time __asm__("DAT_004b74a0");
int __cdecl phase_end(void) __asm__("FUN_0041bbae");

int __cdecl phase_end(void)
{
  long finish = phase_clock();
  long elapsed = phase_elapsed_milliseconds(phase_start_time, finish);
  lib_printf(" - took %lu milliseconds\n", (unsigned long)elapsed);
  return lib_fflush(&diagnostic_stdout);
}

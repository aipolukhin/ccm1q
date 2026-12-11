/* 0041bb78 BINARY: flush the heading before starting the phase timer. */
#include "ccm1q_raw.h"

extern int __cdecl lib_printf(const char *format, ...) __asm__("FID_conflict:_wprintf");
extern int __cdecl lib_fflush(FILE *stream) __asm__("_fflush");
extern FILE diagnostic_stdout __asm__("DAT_004b60a0");
extern long __cdecl phase_clock(void) __asm__("FUN_0041bb30");
extern long phase_start_time __asm__("DAT_004b74a0");
long __cdecl phase_begin(const char *format, const char *name) __asm__("FUN_0041bb78");

long __cdecl phase_begin(const char *format, const char *name)
{
  lib_printf(format, name);
  lib_fflush(&diagnostic_stdout);
  phase_start_time = phase_clock();
  return phase_start_time;
}

/* 0041bb30 BINARY: read the host CRT's process-relative wall clock. */
#include "ccm1q_raw.h"

extern long __cdecl crt_clock(void) __asm__("_clock");
long __cdecl phase_clock(void) __asm__("FUN_0041bb30");

long __cdecl phase_clock(void)
{
  return crt_clock();
}

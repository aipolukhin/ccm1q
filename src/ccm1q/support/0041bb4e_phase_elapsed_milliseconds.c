/* 0041bb4e BINARY: the original scales in 32 bits before signed division. */
#include "ccm1q_raw.h"

long __cdecl phase_elapsed_milliseconds(long start, long finish) __asm__("FUN_0041bb4e");

long __cdecl phase_elapsed_milliseconds(long start, long finish)
{
  long scaled = (long)(((unsigned long)finish - (unsigned long)start) * 1000UL);
  return scaled / 1000L;
}

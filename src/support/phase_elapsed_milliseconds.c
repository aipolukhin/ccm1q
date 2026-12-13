#include "compiler_abi.h"

long __cdecl phase_elapsed_milliseconds(long start, long finish);

long __cdecl phase_elapsed_milliseconds(long start, long finish)
{
  long scaled = (long)(((unsigned long)finish - (unsigned long)start) * 1000UL);
  return scaled / 1000L;
}

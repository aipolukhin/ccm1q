#include "compiler_abi.h"

extern long __cdecl crt_clock(void);
long __cdecl phase_clock(void);

long __cdecl phase_clock(void)
{
  return crt_clock();
}

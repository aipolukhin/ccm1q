#include "compiler_abi.h"

extern long crt_clock(void);
long phase_clock(void)
{
  return crt_clock();
}

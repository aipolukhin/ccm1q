#include "compiler_abi.h"

long crt_clock(void);
long phase_clock(void)
{
  return crt_clock();
}

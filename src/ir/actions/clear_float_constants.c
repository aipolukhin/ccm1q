#include "compiler_abi.h"

extern int float_constants_8;
extern int float_constants_4;
int clear_float_constants(void)
{
  float_constants_8 = 0;
  float_constants_4 = 0;
  return 0;
}

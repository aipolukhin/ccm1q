#include "compiler_abi.h"
#include "host_scalar_types.h"

int constant_fits_width(int number, int width)
{
  return width >= 31 || fits_signed(number, width + 1);
}

#include "compiler_abi.h"
extern int fits_signed(int, int);
int constant_fits_width(int number, int width)
{
  return width >= 31 || fits_signed(number, width + 1);
}

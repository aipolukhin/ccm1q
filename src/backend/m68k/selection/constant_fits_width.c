#include "compiler_abi.h"
extern int __cdecl fits_signed(int, int);
int __cdecl constant_fits_width(int number, int width);

int __cdecl constant_fits_width(int number, int width)
{
  return width >= 31 || fits_signed(number, width + 1);
}

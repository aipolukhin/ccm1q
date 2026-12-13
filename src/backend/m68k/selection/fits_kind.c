#include "compiler_abi.h"

int fits_unsigned(int, int);
int fits_signed(int, int);
int constant_fits_width(int, int);
int fits_kind(int number, int width, int kind)
{
  if ( !kind )
    return fits_unsigned(number, width);
  if ( kind == 1 )
    return fits_signed(number, width);
  return constant_fits_width(number, width);
}

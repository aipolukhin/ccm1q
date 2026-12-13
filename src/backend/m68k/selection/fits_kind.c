#include "compiler_abi.h"
extern int fits_unsigned(int, int);
extern int fits_signed(int, int);
extern int constant_fits_width(int, int);
int fits_kind(int number, int width, int kind)
{
  if ( !kind )
    return fits_unsigned(number, width);
  if ( kind == 1 )
    return fits_signed(number, width);
  return constant_fits_width(number, width);
}

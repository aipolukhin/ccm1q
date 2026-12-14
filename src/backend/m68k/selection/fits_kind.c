#include "compiler_abi.h"
#include "host_scalar_types.h"

int fits_kind(int number, int width, int kind)
{
  if ( !kind )
    return fits_unsigned(number, width);
  if ( kind == 1 )
    return fits_signed(number, width);
  return constant_fits_width(number, width);
}

#include "compiler_abi.h"
extern char narrow_8_allowed;
extern int __cdecl fits_unsigned(int, int);
extern char allow_narrow_unsigned_shift_mode;
int __cdecl narrow_shifted_width(unsigned int number, int width, int shift_count);

int __cdecl narrow_shifted_width(unsigned int number, int width, int shift_count)
{
  int fits_16;
  int fits_8;

  if ( shift_count )
    number >>= shift_count;
  fits_8 = narrow_8_allowed && width > 8 && fits_unsigned(number, 8);
  fits_16 = !fits_8 && allow_narrow_unsigned_shift_mode && width > 16 && fits_unsigned(number, 16);
  if ( fits_8 )
    return 8;
  if ( fits_16 )
    return 16;
  return width;
}

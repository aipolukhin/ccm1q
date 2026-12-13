#include "compiler_abi.h"
extern int __cdecl ccm_divide_fp(int, int, int);
extern char double_1e304;
extern int __cdecl ccm_multiply_fp(int, int, int);
extern char powers_of_ten_base;
extern char powers_of_ten_16_base;
int __cdecl scale_by_power_of_ten(int scaled_double, int decimal_exponent, int divide_by_power);

int __cdecl scale_by_power_of_ten(int scaled_double, int decimal_exponent, int divide_by_power)
{
  int low_exponent_digit;
  int high_exponent_digit;

  if ( decimal_exponent >= 608 )
    return 0;
  if ( decimal_exponent > 304 )
  {
    decimal_exponent -= 304;
    if ( divide_by_power )
      ccm_divide_fp(scaled_double, scaled_double, (int)&double_1e304);
    else
      ccm_multiply_fp(scaled_double, scaled_double, (int)&double_1e304);
  }
  low_exponent_digit = decimal_exponent & 0xF;
  if ( (decimal_exponent & 0xF) != 0 )
  {
    if ( divide_by_power )
      ccm_divide_fp(scaled_double, scaled_double, (int)&powers_of_ten_base + 8 * low_exponent_digit);
    else
      ccm_multiply_fp(scaled_double, scaled_double, (int)&powers_of_ten_base + 8 * low_exponent_digit);
  }
  high_exponent_digit = ((unsigned int)decimal_exponent >> 4) & 0x1F;
  if ( high_exponent_digit )
  {
    if ( divide_by_power )
      ccm_divide_fp(scaled_double, scaled_double, (int)&powers_of_ten_16_base + 8 * high_exponent_digit);
    else
      ccm_multiply_fp(scaled_double, scaled_double, (int)&powers_of_ten_16_base + 8 * high_exponent_digit);
  }
  return 1;
}

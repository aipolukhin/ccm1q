/* 00493598 scale_by_power_of_ten (READ: a target double multiplied (or divided, a3) by 10^a2 from the tables: 10^304 once above 304, 10^(a2 & 15), 10^(16 * (a2 >> 4 & 31)); 0 at 608 or more) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_divide_fp(int a1, int a2, int a3) __asm__("FUN_0048fe7b");
extern _UNKNOWN double_1e304 __asm__("DAT_004a02a0");
extern int __cdecl ccm_multiply_fp(int a1, int a2, int a3) __asm__("FUN_0048fdef");
extern _UNKNOWN powers_of_ten_base __asm__("DAT_004a0190");
extern _UNKNOWN powers_of_ten_16_base __asm__("DAT_004a0208");
int __cdecl scale_by_power_of_ten(int scaled_double, int decimal_exponent, int divide_by_power) __asm__("FUN_00493598");

int __cdecl scale_by_power_of_ten(int scaled_double, int decimal_exponent, int divide_by_power)
{
  int low_exponent_digit; // [esp+Ch] [ebp-4h]
  int high_exponent_digit; // [esp+Ch] [ebp-4h]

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

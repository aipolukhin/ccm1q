#include "compiler_abi.h"
#include "float_arithmetic.h"

extern const unsigned int double_1e304[2];
extern const unsigned int powers_of_ten_base[][2];
extern const unsigned int powers_of_ten_16_base[][2];

int scale_by_power_of_ten(unsigned int *words, int decimal_exponent, int divide_by_power)
{
  enum { EXPONENT_STEP = 16, HIGH_EXPONENT_LIMIT = 304, TOTAL_EXPONENT_LIMIT = 608 };
  int (*scale)(unsigned int *, const unsigned int *, const unsigned int *) =
      divide_by_power ? ccm_divide_fp : ccm_multiply_fp;
  unsigned int exponent;
  unsigned int low_digit;
  unsigned int high_digit;

  if (decimal_exponent >= TOTAL_EXPONENT_LIMIT)
    return 0;
  if (decimal_exponent > HIGH_EXPONENT_LIMIT) {
    decimal_exponent -= HIGH_EXPONENT_LIMIT;
    scale(words, words, double_1e304);
  }

  exponent = decimal_exponent;
  low_digit = exponent % EXPONENT_STEP;
  high_digit = (exponent / EXPONENT_STEP) & 31;
  if (low_digit)
    scale(words, words, powers_of_ten_base[low_digit]);
  if (high_digit)
    scale(words, words, powers_of_ten_16_base[high_digit]);
  return 1;
}

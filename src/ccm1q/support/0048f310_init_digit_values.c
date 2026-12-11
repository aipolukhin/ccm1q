/* 0048f310 init_digit_values (READ: ccm_digit_values: 100 for 0..254, the digit values of 0-9, a-f, A-F) */
#include "ccm1q_raw.h"
extern char ccm_digit_values[256] __asm__("DAT_004becc0");
int init_digit_values() __asm__("FUN_0048f310");

int init_digit_values()
{
  int result; // eax
  int i; // [esp+Ch] [ebp-4h]
  int j; // [esp+Ch] [ebp-4h]
  int k; // [esp+Ch] [ebp-4h]
  int m; // [esp+Ch] [ebp-4h]

  for ( i = 0; i < 255; ++i )
  {
    result = i;
    ccm_digit_values[i] = 100;
  }
  for ( j = 48; j <= 57; ++j )
  {
    result = j - 48;
    ccm_digit_values[j] = j - 48;
  }
  for ( k = 97; k <= 102; ++k )
  {
    result = k - 87;
    ccm_digit_values[k] = k - 87;
  }
  for ( m = 65; m <= 70; ++m )
  {
    result = m - 55;
    ccm_digit_values[m] = m - 55;
  }
  return result;
}

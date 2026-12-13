#include "compiler_abi.h"
extern char ccm_digit_values[256];
int init_digit_values();

int init_digit_values()
{
  int result;
  int i;
  int j;
  int k;
  int m;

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

/* Inverse of init_digit_values (0048f310), from its code: ccm_digit_values 100 for the
   characters 0..254, the digit's value for '0'..'9', 10..15 for 'a'..'f' and 'A'..'F'
   (entry 255 not written); the value the last loop's, 15.  So the table before is lost but
   entry 255 (any): the table after holds (inv_init_digit_values_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char digit_values_init[256] __asm__("DAT_004becc0");
int inv_init_digit_values_holds(int value)
{
  int k, want;
  for ( k = 0; k < 255; ++k )
  {
    want = k >= '0' && k <= '9' ? k - '0' : k >= 'a' && k <= 'f' ? k - 87 : k >= 'A' && k <= 'F' ? k - 55 : 100;
    if ( digit_values_init[k] != want )
      return 0;
  }
  return value == 15;
}

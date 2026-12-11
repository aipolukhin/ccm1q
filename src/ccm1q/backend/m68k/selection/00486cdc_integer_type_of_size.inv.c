/* Inverse of integer_type_of_size (00486cdc), from its code: the eight integer headers
   (signed and unsigned char, short, int, long); the size chooses by the nested tests
   size <= int width, <= short width, <= char width.  So a header has its signedness and
   the sizes: char  size <= min(int, short, char widths);
              short char width < size <= min(int, short widths);
              int   short width < size <= int width;
              long  int width < size. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short char_width_inverse __asm__("DAT_004bdb84");
extern short short_width_inverse __asm__("DAT_004bdb86");
extern short int_width_inverse __asm__("DAT_004bdb88");
extern char integer_headers_inverse[64] __asm__("DAT_004b4b48");   /* 8 headers of 8 bytes: signed, unsigned char ... long */

int inv_integer_type_of_size(const void *header, int *signed_requested, int *low, int *high)
{
  int c = char_width_inverse, s = short_width_inverse, i = int_width_inverse, k;
  int lows[4], highs[4];
  long offset = (const char *)header - integer_headers_inverse;
  if ( offset < 0 || offset >= 64 || offset % 8 )
    return 0;
  k = (int)(offset / 8);
  lows[0] = (int)0x80000000u, highs[0] = i < s ? i : s, highs[0] = highs[0] < c ? highs[0] : c;
  lows[1] = c + 1, highs[1] = i < s ? i : s;
  lows[2] = s + 1, highs[2] = i;
  lows[3] = i + 1, highs[3] = 0x7fffffff;
  *signed_requested = k % 2 == 0;
  *low = lows[k / 2], *high = highs[k / 2];
  return 1;
}

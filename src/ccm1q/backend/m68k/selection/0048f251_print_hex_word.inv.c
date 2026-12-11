/* Inverse of print_hex_word (0048f251), from its code: fprintf "%8.8lX": the number in
   upper-case hex, eight digits.  So the number from the text, 8, or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_print_hex_word(const char *text, unsigned int *number)
{
  char digits[9];
  if ( strspn(text, "0123456789ABCDEF") < 8 )
    return -1;
  memcpy(digits, text, 8), digits[8] = 0;   /* (eight digits exactly: what follows is not the call's) */
  *number = (unsigned int)strtoul(digits, 0, 16);
  return 8;
}

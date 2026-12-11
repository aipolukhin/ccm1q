/* Inverse of hex_text (0048f4c1), from its code: hex_digits(number, 8) without its
   leading zeros, one digit at least.

   inv_hex_text: the number of an upper-case hex text without leading zeros, at most 8
   digits (strtoul, base 16); the characters read, or -1 when the text is not one. */
#include "ccm1q_raw.h"
#include "inverse.h"

unsigned long strtoul(const char *text, char **end, int base);
unsigned int strspn(const char *s, const char *accept);

int inv_hex_text(const char *text, unsigned int *number)
{
  int length = (int)strspn(text, "0123456789ABCDEF");
  if ( !length || length > 8 || (length > 1 && text[0] == '0') )
    return -1;
  *number = (unsigned int)strtoul(text, 0, 16);
  return length;
}

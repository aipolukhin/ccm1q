/* Inverse of hex_digit_value (00492e48), from its code: 0 gives -1; a value from 65 to 90
   gets 32 added; then its place in "0123456789abcdef" (strchr: the value as a byte, the
   terminator found at 16) or -1.  The state is not changed, so a value's preimages are a
   family by the byte: 0..15 the bytes of that digit (a letter also 32 below, from the
   upper range), 16 the nonzero arguments of byte 0, -1 the rest; the value is read by the
   same rule (inv_hex_digit_value_holds: 1 when it is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char hex_digits_value[] __asm__("s_0123456789abcdef_004b5d88");
int inv_hex_digit_value_holds(int c, int value)
{
  const char *at;
  if ( !c )
    return value == -1;
  at = strchr(hex_digits_value, c >= 65 && c <= 90 ? c + 32 : c);
  return value == (at ? (int)(at - hex_digits_value) : -1);
}

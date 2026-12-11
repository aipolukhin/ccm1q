/* Inverse of hex_byte_text (00471825), from its code: sprintf "0x%02.2x": "0x" and the
   number in lower-case hex, at least two digits (no leading zero beyond them).  So the
   number from the text (strspn, strtoul), the characters read, or -1 for another
   spelling. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_hex_byte_text(const char *text, unsigned int *number)
{
  unsigned int n;
  if ( strncmp(text, "0x", 2) )
    return -1;
  n = strspn(text + 2, "0123456789abcdef");
  if ( n < 2 || n > 8 || (n > 2 && text[2] == '0') )
    return -1;
  *number = (unsigned int)strtoul(text + 2, 0, 16);
  return (int)n + 2;
}

/* Inverse of string_hash16 (0041b502), from its code: the string's bytes summed in a byte,
   the value its low 4 bits.  So a value (0..15) has as preimages the strings whose byte
   sum is the value modulo 16 (inv_string_hash16_holds: 1 when the string is one, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_string_hash16_holds(const unsigned char *string, int value)
{
  unsigned int sum = 0;
  while ( *string )
    sum += *string++;
  return value == (int)(sum & 15);
}

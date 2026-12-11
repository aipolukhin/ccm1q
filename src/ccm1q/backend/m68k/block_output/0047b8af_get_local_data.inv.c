/* Inverse of get_local_data (0047b8af), from its code: the location class 0, then each of
   the variable's leading location records (class 81, event at most the index: +0x2c) sets
   it: kind 0 none, 1 'a' (97), 2 '`' (96) with the 28-bit value sign-extended; another
   kind the template error.  So the class and value after come from the last record walked:
   the indices giving them are, per record giving them, from its event to the next record's
   less one, and for class 0 also those below the first record's event (the value then
   any).  The ranges (*lows, *highs), their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_get_local_data(const unsigned int *const *records, signed char location_class, unsigned int location_value, unsigned int *lows, unsigned int *highs, int max)
{
  const unsigned int *r = *records, *next;
  int n = 0;
  if ( location_class == 0 && n < max )
  {
    /* (no record walked: below the first one's event) */
    if ( !r || ((const unsigned char *)r)[20] != 81 )
      return lows[0] = 0, highs[0] = 0xffffffffu, 1;
    if ( r[11] )
      lows[n] = 0, highs[n] = r[11] - 1, ++n;
  }
  for ( ; r && ((const unsigned char *)r)[20] == 81; r = next )
  {
    int kind = (int)(r[1] >> 28 & 7), cls = kind == 1 ? 97 : kind == 2 ? 96 : 0;
    unsigned int value = (r[1] & 0xfffffff) | (r[1] & 0x8000000 ? 0xf0000000u : 0), high;
    next = (const unsigned int *)r[0];
    if ( kind > 2 )
      break;   /* (the template error: past it not inverted) */
    high = next && ((const unsigned char *)next)[20] == 81 ? next[11] - 1 : 0xffffffffu;
    if ( next && ((const unsigned char *)next)[20] == 81 && next[11] <= r[11] )
      continue;   /* (the next one taken at the same events: this one never last) */
    if ( cls == location_class && (!cls || value == location_value) && n < max )
      lows[n] = r[11], highs[n] = high, ++n;
  }
  return n;
}

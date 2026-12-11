/* Inverse of terminate_counted_text (00405f2a), from its code: the byte after a counted
   text (its signed length byte +4, characters from +8) set to zero; the value the record.
   So the byte before is lost (any); the record now has the zero there and is the value,
   or (a length of -4: the zero written over the length itself) its length byte is zero
   (inv_terminate_counted_text_holds: 1 when either, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_terminate_counted_text_holds(const unsigned char *record, const unsigned char *value)
{
  return value == record && (!record[4] || !record[8 + (signed char)record[4]]);
}

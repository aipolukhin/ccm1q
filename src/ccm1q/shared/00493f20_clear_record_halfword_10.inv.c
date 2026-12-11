/* Inverse of clear_record_halfword_10 (00493f20), from its code: the record's halfword +0x0a
   and byte +2 set to zero; the value the record.  So those before are lost (any); now zero
   and the value the record (inv_clear_record_halfword_10_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_clear_record_halfword_10_holds(const unsigned char *record, const unsigned char *value)
{
  return value == record && !*(const unsigned short *)(record + 10) && !record[2];
}

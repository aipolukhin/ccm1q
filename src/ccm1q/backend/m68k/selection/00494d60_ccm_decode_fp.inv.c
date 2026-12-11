/* Inverse of ccm_decode_fp (00494d60), from its code: a double's sign into flag bit 0,
   its exponent into the record's exponent, its 52 mantissa bits into hi bits 30..0 and lo
   bits 31..11; exponent 2047: infinity (flag 2) or NaN (flags 4 quiet / 8, by the top
   mantissa bit), the exponent kept; another nonzero exponent: the implicit bit into hi
   bit 31 and the exponent less 1023; 0 with a mantissa: -1022; zero: 0.  The record's
   reserved half and other flag bits are left.  So a record of that shape gives its one
   double (1), or none (0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_decode_fp(const InvRecord16 *record, unsigned int *words)
{
  unsigned int kind = record->flags >> 2 & 3, sign = record->flags & 1, e;
  int mantissa = record->hi & 0x7fffffff || record->lo;
  if ( record->lo & 0x7ff )
    return 0;
  if ( record->flags & 2 || kind )
  {
    if ( record->exponent != 2047 || record->hi >> 31 || (record->flags & 2 ? kind || mantissa : !mantissa || kind != (record->hi & 0x40000000 ? 1u : 2u)) )
      return 0;
    e = 2047;
  }
  else if ( record->hi >> 31 )
  {
    if ( record->exponent < -1022 || record->exponent > 1023 )
      return 0;
    e = (unsigned int)(record->exponent + 1023);
  }
  else if ( mantissa )
  {
    if ( record->exponent != -1022 )
      return 0;
    e = 0;
  }
  else
  {
    if ( record->exponent )
      return 0;
    e = 0;
  }
  words[0] = sign << 31 | e << 20 | (record->hi >> 11 & 0xfffff);
  words[1] = (record->hi & 0x7ff) << 21 | record->lo >> 11;
  return 1;
}

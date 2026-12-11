/* Inverse of ccm1q_decode_scalar (00495f50), from its code: the float's decode_fp: its
   sign, exponent (255: infinity or NaN, kept; else the implicit bit and less 127; 0 with
   a mantissa -126), its 23 mantissa bits into hi bits 30..8; lo, the reserved half and
   the other flag bits are left.  So a record of that shape gives its one float. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm1q_decode_scalar(const InvRecord16 *record, unsigned int *word)
{
  unsigned int kind = record->flags >> 2 & 3, sign = record->flags & 1, e;
  int mantissa = (record->hi & 0x7fffffff) != 0;
  if ( record->hi & 0xff )
    return 0;
  if ( record->flags & 2 || kind )
  {
    if ( record->exponent != 255 || record->hi >> 31 || (record->flags & 2 ? kind || mantissa : !mantissa || kind != (record->hi & 0x40000000 ? 1u : 2u)) )
      return 0;
    e = 255;
  }
  else if ( record->hi >> 31 )
  {
    if ( record->exponent < -126 || record->exponent > 127 )
      return 0;
    e = (unsigned int)(record->exponent + 127);
  }
  else if ( mantissa )
  {
    if ( record->exponent != -126 )
      return 0;
    e = 0;
  }
  else
  {
    if ( record->exponent )
      return 0;
    e = 0;
  }
  *word = sign << 31 | e << 23 | (record->hi >> 8 & 0x7fffff);
  return 1;
}

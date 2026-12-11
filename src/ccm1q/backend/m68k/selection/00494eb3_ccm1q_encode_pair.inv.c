/* Inverse of ccm1q_encode_pair (00494eb3), from its code.  Its paths: a NaN kind (flags
   bits 2..3) gives exponent 2047, hi bits 30..11 and lo bits 31..11 as the mantissa, a
   zero one replaced by all ones, the quiet bit set for kind 1 and cleared else; the
   infinity flag gives +-infinity; a mantissa (hi or lo) with exponent -1022 gives hi bits
   31..11 under the sign (hi bit 31 the exponent's low bit: 1 or 0); another exponent its
   field + 1023 (the inverse keeps to -1023..1024, where it does not reach the sign: an
   exponent outside ORs into it and is not inverted; 1024 gives the NaN/infinity field
   too); no mantissa gives +0.  So a double
   comes from the records of some of those families: each family fixes the flag, hi and lo
   bits under its care masks and an exponent range (a nonzero mantissa when said). */
#include "ccm1q_raw.h"
#include "inverse.h"

static void family(InvEncodeFamily *f, unsigned int flags_care, unsigned int flags_bits, unsigned int hi_care, unsigned int hi_bits,
                   unsigned int lo_care, unsigned int lo_bits, int low, int high, int nonzero)
{
  f->flags_care = flags_care, f->flags_bits = flags_bits, f->hi_care = hi_care, f->hi_bits = hi_bits;
  f->lo_care = lo_care, f->lo_bits = lo_bits, f->exponent_low = low, f->exponent_high = high, f->nonzero = nonzero;
}

int inv_ccm1q_encode_pair(const unsigned int *words, InvEncodeFamily *families)
{
  unsigned int d0 = words[0], d1 = words[1], sign = d0 >> 31, e = d0 >> 20 & 0x7ff, mantissa_high = d0 & 0xfffff;
  int n = 0, k;
  if ( e == 0x7ff && (mantissa_high || d1) )
  {
    /* NaNs: the quiet bit (19) by the kind, hi bits 31, 30 and lo bits 10..0 free; the
       mantissa as it is when not all 0 (bits 18..0 and the low word), or replaced by
       all ones from a zero one */
    unsigned int kinds[2], count = 0;
    if ( d0 >> 19 & 1 )
      kinds[count++] = 4;
    else
      kinds[count++] = 8, kinds[count++] = 0xc;
    for ( k = 0; k < (int)count; ++k )
    {
      if ( (d0 & 0x7ffff) || d1 )
        family(&families[n++], 0xc | 1, kinds[k] | sign, 0x3fffffff, (d0 & 0x7ffff) << 11 | d1 >> 21, 0xfffff800, d1 << 11, -32768, 32767, 0);
      if ( (d0 & 0x7ffff) == 0x7ffff && d1 == 0xffffffffu )
        family(&families[n++], 0xc | 1, kinds[k] | sign, 0x3fffffff, 0, 0xfffff800, 0, -32768, 32767, 0);
    }
  }
  if ( e == 0x7ff && !mantissa_high && !d1 )
    family(&families[n++], 0xc | 2 | 1, 2 | sign, 0, 0, 0, 0, -32768, 32767, 0);   /* infinity */
  /* a mantissa: exponent -1022 (hi bit 31 the exponent's low bit), or another exponent
     (-1023..1024: its field without reaching the sign) */
  if ( e <= 1 )
    family(&families[n++], 0xc | 2 | 1, sign, 0xffffffff, e << 31 | mantissa_high << 11 | d1 >> 21, 0xfffff800, d1 << 11, -1022, -1022, 1);
  if ( e != 1 )
    family(&families[n++], 0xc | 2 | 1, sign, 0x7fffffff, mantissa_high << 11 | d1 >> 21, 0xfffff800, d1 << 11, (int)e - 1023, (int)e - 1023, 1);
  if ( !d0 && !d1 )
    family(&families[n++], 0xc | 2, 0, 0xffffffff, 0, 0xffffffff, 0, -32768, 32767, 0);   /* no mantissa: +0, any sign */
  return n;
}

int inv_ccm1q_encode_pair_family_holds(const InvEncodeFamily *f, const InvRecord16 *record)
{
  return (record->flags & f->flags_care) == f->flags_bits && (record->hi & f->hi_care) == f->hi_bits && (record->lo & f->lo_care) == f->lo_bits
         && record->exponent >= f->exponent_low && record->exponent <= f->exponent_high
         && (!f->nonzero || record->hi || (f->nonzero == 1 && record->lo));   /* (2: the hi word nonzero) */
}

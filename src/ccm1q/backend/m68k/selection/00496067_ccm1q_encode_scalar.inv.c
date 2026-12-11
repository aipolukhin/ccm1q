/* Inverse of ccm1q_encode_scalar (00496067), from its code: encode_pair's paths for a
   float: a NaN kind gives exponent 255 and hi bits 30..8 as the mantissa (its low 18 bits
   all ones when 0), then bit 18 set for kind 1 and cleared else (the code's 0x40000); the
   infinity flag +-infinity; a mantissa (hi only) with exponent -126 hi bits 31..8 under
   the sign, another exponent its field + 127 (kept to -127..128); no mantissa +0.  lo is
   not read (free).  So a float comes from the records of those families. */
#include "ccm1q_raw.h"
#include "inverse.h"

static void family(InvEncodeFamily *f, unsigned int flags_care, unsigned int flags_bits, unsigned int hi_care, unsigned int hi_bits, int low, int high,
                   int nonzero)
{
  f->flags_care = flags_care, f->flags_bits = flags_bits, f->hi_care = hi_care, f->hi_bits = hi_bits;
  f->lo_care = 0, f->lo_bits = 0, f->exponent_low = low, f->exponent_high = high, f->nonzero = nonzero;
}

int inv_ccm1q_encode_scalar(unsigned int word, InvEncodeFamily *families)
{
  unsigned int sign = word >> 31, e = word >> 23 & 0xff, mantissa = word & 0x7fffff, care = 0x78000000 | 0x03ffff00;
  int n = 0, k;
  if ( e == 0xff && mantissa )
  {
    /* NaNs: its quiet bit is bit 18 (0x40000, the code's), from the kind; hi bit 26 under
       it free; hi bits 25..8 the low 18 mantissa bits, or all ones from zero ones */
    unsigned int kinds[2], count = 0, top = (word & 0x780000) << 8;
    if ( word >> 18 & 1 )
      kinds[count++] = 4;
    else
      kinds[count++] = 8, kinds[count++] = 0xc;
    for ( k = 0; k < (int)count; ++k )
    {
      if ( word & 0x3ffff )
        family(&families[n++], 0xc | 1, kinds[k] | sign, care, top | (word & 0x3ffff) << 8, -32768, 32767, 0);
      if ( (word & 0x3ffff) == 0x3ffff )
        family(&families[n++], 0xc | 1, kinds[k] | sign, care, top, -32768, 32767, 0);
    }
  }
  if ( e == 0xff && !mantissa )
    family(&families[n++], 0xc | 2 | 1, 2 | sign, 0, 0, -32768, 32767, 0);
  if ( e <= 1 )
    family(&families[n++], 0xc | 2 | 1, sign, 0xffffff00, e << 31 | mantissa << 8, -126, -126, 2);
  if ( e != 1 )
    family(&families[n++], 0xc | 2 | 1, sign, 0x7fffff00, mantissa << 8, (int)e - 127, (int)e - 127, 2);   /* (a nonzero hi: lo is not read) */
  if ( !word )
    family(&families[n++], 0xc | 2, 0, 0xffffffff, 0, -32768, 32767, 0);   /* (hi 0, lo any) */
  return n;
}

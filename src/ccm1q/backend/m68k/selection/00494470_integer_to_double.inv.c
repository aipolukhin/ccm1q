/* Inverse of integer_to_double (00494470), from its code: the unpacked record gets mantissa hi
   the integer's magnitude V (-integer, the sign flag set, when signed_value and integer < 0;
   else the integer as unsigned, the sign flag cleared), lo 0, exponent 31, flags bits 1..3
   cleared (bits 4..31 the stack's: any), and ccm_encode_fp writes the destination words.  So
   the words' pieces (inv_ccm_encode_fp) give V by the normalized exponent e = 31 - z (z the
   leading zeros of V, e in 0..31) and N = V << (63 - e): a piece's N interval is a V interval
   at each e (path 1), any V of the exponent (path 4), any V (path 3); paths 2 and 5 need e
   below -1022 or above 1023 (none here).  A V with the sign cleared is the integer (int)V,
   signed_value any below 2^31 and zero from 2^31; a V with the sign set is the integer -V,
   V in 1..2^31, signed_value nonzero.  (inv_integer_to_double: the families, -1 when a piece
   asks for an exponent of 0..31 by a mask (path 5) or a shift (path 2); the value is
   ccm_encode_fp's, which the caller drops.) */
#include "ccm1q_raw.h"
#include "inverse.h"

static int family(InvIntegerToDouble *out, int n, int max, long long low, long long high, int signed_value)
{
  if ( n >= max || low > high )
    return n;
  out[n].integer_low = (int)low, out[n].integer_high = (int)high, out[n].signed_value = signed_value;
  return n + 1;
}

/* V in [low, high] with the sign s */
static int magnitudes(InvIntegerToDouble *out, int n, int max, int s, unsigned long long low, unsigned long long high)
{
  if ( low > high )
    return n;
  if ( s )
  {
    if ( low < 1 )
      low = 1;
    if ( high > 0x80000000ull )
      high = 0x80000000ull;
    return family(out, n, max, -(long long)high, -(long long)low, 1);
  }
  n = family(out, n, max, (long long)low, (long long)(high < 0x7fffffffull ? high : 0x7fffffffull), -1);
  if ( high >= 0x80000000ull )   /* (the integer negative as int: signed_value zero) */
    n = family(out, n, max, (long long)(low > 0x80000000ull ? low : 0x80000000ull) - 0x100000000ll, (long long)high - 0x100000000ll, 0);
  return n;
}

int inv_integer_to_double(const unsigned int *words, InvIntegerToDouble *out, int max)
{
  static InvEncodeFpPiece pieces[96];
  int count = inv_ccm_encode_fp(words, pieces, 96), k, s, e, n = 0;
  for ( k = 0; k < count; ++k )
  {
    const InvEncodeFpPiece *p = &pieces[k];
    int e_low = p->e_low < 0 ? 0 : p->e_low, e_high = p->e_high > 31 ? 31 : p->e_high;
    if ( p->flags_bits & p->flags_care & 0xe )
      continue;   /* (bits 1..3 cleared) */
    for ( s = 0; s < 2; ++s )
    {
      if ( (p->flags_care & 1) && (unsigned int)s != (p->flags_bits & 1) )
        continue;
      switch ( p->path )
      {
        case 0:
          n = magnitudes(out, n, max, s, 0, 0);
          break;
        case 3:
          n = magnitudes(out, n, max, s, 0, 0xffffffffull);
          break;
        case 1: case 4:
          for ( e = e_low; e <= e_high; ++e )   /* (the exponent classes of V, not its values) */
          {
            int shift = 63 - e;
            unsigned long long low = 1ull << e, high = (2ull << e) - 1;
            if ( p->path == 1 )
            {
              unsigned long long a = (p->n_low >> shift) + ((p->n_low & ((1ull << shift) - 1)) != 0), b = p->n_high >> shift;
              low = a > low ? a : low, high = b < high ? b : high;
            }
            n = magnitudes(out, n, max, s, low, high);
          }
          break;
        default:
          if ( e_low <= e_high )
            return -1;
          break;
      }
    }
  }
  return n;
}

int inv_integer_to_double_holds(const InvIntegerToDouble *f, int integer, int signed_value)
{
  return integer >= f->integer_low && integer <= f->integer_high && (f->signed_value < 0 || !signed_value == !f->signed_value);
}

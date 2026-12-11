/* Inverse of ccm_narrow_float_encoding (00493705), from its code: decode_fp of the double,
   then round_to_float.  The doubles that decode into a record of round_to_float's families:
   normal ones (exponent field the record exponent + 1023, the implicit bit the hi word's
   top bit, the mantissa's top 31 bits its bits 30..0, the low 21 bits free), zeros (hi 0,
   exponent 0), infinities (the flag, hi 0); denormals (hi words without the top bit,
   normalized by normalize32 to the tiny path: +0) as order-key intervals; NaNs (another
   path) not modelled.  So per family the doubles as
   care/bits pieces over the two words for one exponent, or key intervals (signed order
   keys, inv_ccm_compare_fp_order_key) for an exponent range: their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int piece(InvDoublePiece *out, int n, int max, int interval, unsigned int care0, unsigned int bits0, unsigned int care1, unsigned int bits1, long long low,
                 long long high)
{
  if ( n >= max )
    return n;
  out[n].interval = interval, out[n].care[0] = care0, out[n].bits[0] = bits0, out[n].care[1] = care1, out[n].bits[1] = bits1;
  out[n].low = low, out[n].high = high;
  return n + 1;
}

int inv_ccm_narrow_float_encoding(unsigned int word, InvDoublePiece *out, int max)
{
  static InvEncodeFamily f[256];
  int c = inv_round_to_float(word, f, 256), k, n = 0, sign;
  for ( k = 0; k < c; ++k )
    for ( sign = 0; sign < 2; ++sign )
    {
      const InvEncodeFamily *g = &f[k];
      unsigned int flags = (unsigned int)sign, sign_bit = sign ? 0x80000000u : 0;
      int low = g->exponent_low, high = g->exponent_high;
      if ( (g->flags_care & 1) && (g->flags_bits & 1) != flags )
        continue;
      /* normal doubles: kind and infinity flags 0; the top hi bit set */
      if ( !(g->flags_bits & 0xe) && (!(g->hi_care >> 31) || g->hi_bits >> 31) )
      {
        int e_low = low + 1023 < 1 ? 1 : low + 1023, e_high = high + 1023 > 2046 ? 2046 : high + 1023;
        if ( e_low <= e_high )
        {
          if ( e_low == e_high )
          {
            unsigned int hc = g->hi_care & 0x7fffffffu, hb = g->hi_bits & 0x7fffffffu;
            n = piece(out, n, max, 0, 0xfff00000u | (hc >> 11), sign_bit | (unsigned int)e_low << 20 | (hb >> 11), hc << 21, hb << 21, 0, 0);
          }
          else if ( !(g->hi_care & 0x7fffffffu) )
          {
            long long a = (long long)e_low << 52, b = ((long long)e_high << 52) | 0xfffffffffffffll;
            n = sign ? piece(out, n, max, 1, 0, 0, 0, 0, -b - 1, -a - 1) : piece(out, n, max, 1, 0, 0, 0, 0, a, b);
          }
        }
      }
      /* denormal doubles (hi without its top bit, nonzero, exponent -1022): the families of
         unnormalized hi words */
      if ( !(g->flags_bits & 0xe) && (g->hi_care & 0x80000000u) && !(g->hi_bits >> 31) && g->nonzero == 2 && low <= -1022 && high >= -1022 )
        n = sign ? piece(out, n, max, 1, 0, 0, 0, 0, -0xfffffffffffffll - 1, -2) : piece(out, n, max, 1, 0, 0, 0, 0, 1, 0xfffffffffffffll);
      /* zeros: hi 0, exponent 0 */
      if ( !(g->flags_bits & 0xe) && !g->hi_bits && low <= 0 && high >= 0 && !g->nonzero )
        n = piece(out, n, max, 0, 0xffffffffu, sign_bit, 0xffffffffu, 0, 0, 0);
      /* infinities: the flag, hi 0 (exponent 2047, its record exponent: any family that allows it) */
      if ( (!(g->flags_care & 2) || (g->flags_bits & 2)) && !(g->flags_bits & 0xc) && !g->hi_bits && low <= 2047 && high >= 2047 && !g->nonzero )
        n = piece(out, n, max, 0, 0xffffffffu, sign_bit | 0x7ff00000u, 0xffffffffu, 0, 0, 0);
    }
  return n;
}

int inv_ccm_narrow_float_encoding_pieces_hold(const InvDoublePiece *p, int n, const unsigned int *words)
{
  int k, nan;
  long long key = inv_ccm_compare_fp_order_key(words, &nan);
  for ( k = 0; k < n; ++k )
  {
    int e = (int)(words[0] >> 20 & 0x7ff);
    if ( p[k].interval == 1 ? !nan && key >= p[k].low && key <= p[k].high
         : p[k].interval == 2 ? e >= p[k].exponent_low && e <= p[k].exponent_high && (words[0] & p[k].care[0]) == p[k].bits[0] && (words[1] & p[k].care[1]) == p[k].bits[1]
                              : (words[0] & p[k].care[0]) == p[k].bits[0] && (words[1] & p[k].care[1]) == p[k].bits[1] )
      return 1;
  }
  return 0;
}

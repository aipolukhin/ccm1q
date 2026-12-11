/* Inverse of ccm_encode_fp (004945a0), from its code: a record (hi:lo the 64-bit mantissa,
   a short exponent, flags) with a mantissa is normalized (normalize64: N = m << z, the
   exponent less z, as a short); below -1022 the mantissa shifted right by -1022 - e
   (sds_shift; past 63 the mantissa and exponent 0) at -1022; up to 1023 it is rounded to
   53 bits (+1024 then the low 11 bits cleared, a tie 1024 to even by bit 11; a carry out of
   64 bits shifts back with the top bit and the exponent one up; the tie
   0xfffffffffffff400 at 1023 sets the infinity flag instead); a nonzero result above 1023,
   or an exponent above 1023 from the start, the infinity flag (no rounding then); no
   mantissa: the exponent 0; then encode_pair.  So the rounded mantissa M' = K * 2048
   comes from N in I(K) = [2048K - 1024, 2048K + 1024] (K even) or [2048K - 1023, 2048K +
   1023] (K odd), and a double gives the pieces (inv_ccm_encode_fp_piece_holds reads a record
   by them):
     path 0 no mantissa (any exponent); 1 N in [n_low, n_high] at e in [e_low, e_high];
     2 N >> (-1022 - e) in [n_low, n_high] (e from -1085 to -1023); 3 any mantissa and
     exponent (the infinity flag given); 4 any N (e below -1085: the mantissa dropped);
     5 N & care == bits at e (above 1023: not rounded).
   The flags: bit 0 the sign, bits 1..3 as the path needs, the others any (kept). */
#include "ccm1q_raw.h"
#include "inverse.h"

#define TOP 0x8000000000000000ull

static int put(InvEncodeFpPiece *p, int n, int max, unsigned int flags_care, unsigned int flags_bits, int path, unsigned long long low, unsigned long long high,
               int e_low, int e_high)
{
  if ( n >= max || low > high || e_low > e_high )
    return n;
  p[n].flags_care = flags_care, p[n].flags_bits = flags_bits, p[n].path = path, p[n].n_low = low, p[n].n_high = high, p[n].e_low = e_low, p[n].e_high = e_high;
  p[n].n_care = 0, p[n].n_bits = 0;
  return n + 1;
}

/* I(K) within [floor, ceiling] */
static int round_interval(unsigned long long k, unsigned long long floor, unsigned long long ceiling, unsigned long long *low, unsigned long long *high)
{
  unsigned long long centre = k << 11, half = k & 1 ? 1023 : 1024;
  *low = centre >= half ? centre - half : 0;
  *high = centre + half < centre ? ~0ull : centre + half;
  if ( k >> 53 )
    return 0;
  if ( *low < floor )
    *low = floor;
  if ( *high > ceiling )
    *high = ceiling;
  return *low <= *high;
}

/* the rounded pieces of a mantissa M' (the exponent e' for a number, or any for a NaN) */
static int rounded(InvEncodeFpPiece *p, int n, int max, unsigned int flags_care, unsigned int flags_bits, unsigned long long m, int e_low, int e_high, int nan)
{
  unsigned long long k = m >> 11, low, high;
  if ( m & 0x7ff )
    return n;
  /* normalized N rounded at its exponent (the 1023 tie excluded for a number) */
  if ( (m & TOP) && e_high >= -1022 && round_interval(k, TOP, ~0ull, &low, &high) )
  {
    int l = e_low < -1022 ? -1022 : e_low, h = e_high > 1023 ? 1023 : e_high;
    if ( !nan && h == 1023 && high == 0xfffffffffffff400ull )
    {
      n = put(p, n, max, flags_care, flags_bits, 1, low, high, l, h - 1);
      n = put(p, n, max, flags_care, flags_bits, 1, low, high - 1, h, h);
    }
    else
      n = put(p, n, max, flags_care, flags_bits, 1, low, high, l, h);
  }
  /* a carry: 2^63 one exponent up */
  if ( m == TOP )
  {
    int l = nan ? e_low : e_low - 1, h = nan ? e_high : e_high - 1;   /* (a number one exponent below; a NaN's any) */
    n = put(p, n, max, flags_care, flags_bits, 1, ~0ull - 1023, ~0ull, l < -1022 ? -1022 : l, h > 1023 ? 1023 : h);
  }
  /* shifted below -1022: N' = N >> (-1022 - e) rounded at -1022 */
  if ( e_low <= -1022 && e_high >= -1022 && round_interval(k, 0, TOP - 1, &low, &high) )
    n = put(p, n, max, flags_care, flags_bits, 2, low, high, -1085, -1023);
  return n;
}

int inv_ccm_encode_fp(const unsigned int *words, InvEncodeFpPiece *p, int max)
{
  unsigned int d0 = words[0], d1 = words[1], sign = d0 >> 31, field = d0 >> 20 & 0x7ff;
  unsigned long long mant = (unsigned long long)(d0 & 0xfffff) << 32 | d1;
  int n = 0;
  if ( field == 0x7ff && !mant )
  {
    n = put(p, n, max, 0xf, sign | 2, 3, 0, 0, -32768, 32767);   /* the infinity flag given */
    n = put(p, n, max, 0xf, sign, 1, TOP, ~0ull, 1024, 32767);   /* above 1023 */
    n = put(p, n, max, 0xf, sign, 1, ~0ull - 1023, ~0ull, 1023, 1023);   /* a carry out of 1023 */
    n = put(p, n, max, 0xf, sign, 1, 0xfffffffffffff400ull, 0xfffffffffffff400ull, 1023, 1023);   /* the tie at 1023 */
    return n;
  }
  if ( field == 0x7ff )
  {
    /* NaNs: the kind by the quiet bit, the payload hi bits 29..11 and lo bits 31..11 (hi
       bits 31 and 30 any); an all-ones payload also from no mantissa */
    unsigned int kinds[2], count = 0, k, b;
    unsigned long long payload = (unsigned long long)(d0 & 0x7ffff) << 43 | (unsigned long long)d1 << 11;
    int all_ones = (d0 & 0x7ffff) == 0x7ffff && d1 == 0xffffffffu;
    if ( d0 >> 19 & 1 )
      kinds[count++] = 4;
    else
      kinds[count++] = 8, kinds[count++] = 0xc;
    for ( k = 0; k < count; ++k )
      for ( b = 0; b < (all_ones ? 2u : 1u); ++b )
      {
        unsigned long long bits = b ? 0 : payload;
        unsigned int c;
        for ( c = 0; c < 4; ++c )
          n = rounded(p, n, max, 0xd, kinds[k] | sign, bits | (unsigned long long)c << 62, -32768, 32767, 1);
        if ( n < max )
          p[n].flags_care = 0xd, p[n].flags_bits = kinds[k] | sign, p[n].path = 5, p[n].e_low = 1024, p[n].e_high = 32767,
          p[n].n_care = TOP | 0x3ffffffffffff800ull, p[n].n_bits = TOP | bits, p[n].n_low = 0, p[n].n_high = ~0ull, ++n;
        if ( b )
        {
          n = put(p, n, max, 0xd, kinds[k] | sign, 0, 0, 0, -32768, 32767);
          n = put(p, n, max, 0xd, kinds[k] | sign, 4, 0, ~0ull, -32768, -1086);
        }
      }
    return n;
  }
  if ( !d0 && !d1 )
  {
    /* +0 (no -0 comes out): no mantissa, a mantissa dropped, or rounded to 0 below -1022 */
    n = put(p, n, max, 0xe, 0, 0, 0, 0, -32768, 32767);
    n = put(p, n, max, 0xe, 0, 4, 0, ~0ull, -32768, -1086);
    n = put(p, n, max, 0xe, 0, 2, 0, 1024, -1085, -1023);
    return n;
  }
  if ( field == 0 && !mant )
    return 0;   /* (-0) */
  if ( field == 0 )
    return rounded(p, n, max, 0xf, sign, mant << 11, -1022, -1022, 0);
  return rounded(p, n, max, 0xf, sign, TOP | mant << 11, (int)field - 1023, (int)field - 1023, 0);
}

int inv_ccm_encode_fp_piece_holds(const InvEncodeFpPiece *piece, const InvRecord16 *record)
{
  unsigned long long m = (unsigned long long)record->hi << 32 | record->lo, normal;
  int z, e, s;
  if ( (record->flags & piece->flags_care) != piece->flags_bits )
    return 0;
  if ( piece->path == 3 )
    return 1;
  if ( piece->path == 0 )
    return !m;
  if ( !m )
    return 0;
  z = __builtin_clzll(m), normal = m << z, e = (short)(record->exponent - z);
  if ( e < piece->e_low || e > piece->e_high )
    return 0;
  switch ( piece->path )
  {
    case 1:
      return normal >= piece->n_low && normal <= piece->n_high;
    case 2:
      s = -1022 - e;
      return s >= 1 && s <= 63 && (normal >> s) >= piece->n_low && (normal >> s) <= piece->n_high;
    case 4:
      return 1;
    case 5:
      return (normal & piece->n_care) == piece->n_bits;
  }
  return 0;
}

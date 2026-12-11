/* Inverse of ccm_divide_fp (0048fe7b), from its code: both doubles decoded (as in
   ccm_multiply_fp's inverse), the signs' xor, the exponents' difference, the infinity and
   NaN flags cleared; the numerator's mantissa N shifted right one into the remainder, its
   low bit the quotient's top bit, divide64 by the denominator's mantissa Dm (the quotient
   q); encode_fp of (q, the difference).  With a remainder N >> 1 below Dm (divide64's
   plain domain) q = floor(N 2^63 / Dm).  So for the result and the numerator the
   denominators are the boxes (as ccm_multiply_fp's): per encode_fp piece, exponent e and
   shift z, q lies in an interval [m_low, m_high], so Dm in [floor(N 2^63 / (m_high + 1)) +
   1, floor(N 2^63 / m_low)] above N >> 1, its exponent the numerator's - e - z.  The
   denominators with Dm at most N >> 1 (zero, small denormals, the 2047 field's small
   mantissas) are divide64's overflow domain: not inverted (*overflow_any 1 when such
   denominators exist).  Their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

#define TOP 0x8000000000000000ull

static unsigned long long divide_128(unsigned long long high, unsigned long long low, unsigned long long divisor, unsigned long long *remainder)
{
  unsigned long long quotient = 0;
  int k;
  for ( k = 0; k < 64; ++k )
  {
    int top = (int)(high >> 63);
    high = high << 1 | low >> 63, low <<= 1, quotient <<= 1;
    if ( top || high >= divisor )
      high -= divisor, quotient |= 1;
  }
  *remainder = high;
  return quotient;
}

/* floor(X / m) for X = (high:low), saturated at 2^64 - 1 */
static unsigned long long quotient_of(unsigned long long high, unsigned long long low, unsigned long long m)
{
  unsigned long long r;
  return high >= m ? ~0ull : divide_128(high, low, m, &r);
}

static int box(InvFpBox *boxes, int n, int max, int sign, int field_low, int field_high, unsigned long long k_low, unsigned long long k_high)
{
  if ( n >= max || field_low > field_high || k_low > k_high )
    return n;
  boxes[n].sign = sign, boxes[n].field_low = field_low, boxes[n].field_high = field_high, boxes[n].k_low = k_low, boxes[n].k_high = k_high;
  return n + 1;
}

/* denominators with Dm in [y_low, y_high] and exponent in [de_low, de_high] */
static int boxes_of(InvFpBox *boxes, int n, int max, int sign, unsigned long long y_low, unsigned long long y_high, int de_low, int de_high)
{
  unsigned long long k_low, k_high;
  if ( y_high >= TOP && de_high >= -1022 && de_low <= 1023 )
  {
    k_low = y_low <= TOP ? 0 : (y_low - TOP + 2047) >> 11, k_high = (y_high - TOP) >> 11;
    if ( k_high > 0xfffffffffffffull )
      k_high = 0xfffffffffffffull;
    n = box(boxes, n, max, sign, (de_low < -1022 ? -1022 : de_low) + 1023, (de_high > 1023 ? 1023 : de_high) + 1023, k_low, k_high);
  }
  if ( y_low <= 0xfffffffffffff800ull )
  {
    k_low = (y_low + 2047) >> 11, k_high = y_high >> 11;
    if ( k_high > 0xfffffffffffffull )
      k_high = 0xfffffffffffffull;
    if ( de_low <= -1022 && de_high >= -1022 )
      n = box(boxes, n, max, sign, 0, 0, k_low ? k_low : 1, k_high);
    if ( de_low <= 2047 && de_high >= 2047 )
      n = box(boxes, n, max, sign, 2047, 2047, k_low, k_high);
  }
  return n;
}

int inv_ccm_divide_fp(const unsigned int *result, const unsigned int *numerator, InvFpBox *boxes, int max, int *overflow_any)
{
  static InvEncodeFpPiece pieces[96];
  unsigned int f = numerator[0] >> 20 & 0x7ff, sign_numerator = numerator[0] >> 31;
  unsigned long long mant = (unsigned long long)(numerator[0] & 0xfffff) << 32 | numerator[1], nm, x_high, x_low, floor_dm;
  int ne, count = inv_ccm_encode_fp(result, pieces, 96), p, n = 0, z, e;
  if ( f == 2047 )
    nm = mant << 11, ne = 2047;
  else if ( f )
    nm = TOP | mant << 11, ne = (int)f - 1023;
  else
    nm = mant << 11, ne = mant ? -1022 : 0;
  x_high = nm >> 1, x_low = (nm & 1) << 63;   /* (X = N 2^63) */
  floor_dm = x_high + 1;   /* (the plain domain: Dm above N >> 1) */
  *overflow_any = 1;   /* (zero denominators always lie there) */
  for ( p = 0; p < count; ++p )
  {
    const InvEncodeFpPiece *pc = &pieces[p];
    int sign = -1;
    if ( pc->flags_bits & pc->flags_care & 0xe )
      continue;
    if ( pc->flags_care & 1 )
      sign = (int)((pc->flags_bits & 1) ^ sign_numerator);
    if ( pc->path == 0 )
    {
      /* q = 0: Dm above X (or X = 0: any Dm of the plain domain) */
      unsigned long long y_low = nm ? quotient_of(x_high, x_low, 1) : 0;
      if ( nm && y_low == ~0ull )
        continue;
      n = boxes_of(boxes, n, max, sign, (nm ? y_low + 1 : 0) < floor_dm ? floor_dm : nm ? y_low + 1 : 0, ~0ull, -32768, 32767);
      continue;
    }
    if ( pc->path != 1 && pc->path != 2 && pc->path != 4 )
      continue;
    for ( e = pc->e_low; e <= pc->e_high; e = pc->path == 2 ? e + 1 : pc->e_high + 1 )
      for ( z = 0; z < 64; ++z )
      {
        unsigned long long n_low = pc->n_low, n_high = pc->n_high, m_low, m_high, y_low, y_high;
        int de_low, de_high;
        if ( pc->path == 2 )
        {
          int s = -1022 - e;
          if ( s < 1 || s > 63 || pc->n_low >> (64 - s) )
            continue;
          n_low = pc->n_low << s, n_high = (pc->n_high + 1) >> (64 - s) ? ~0ull : ((pc->n_high + 1) << s) - 1;
          if ( n_low < TOP )
            n_low = TOP;
        }
        else if ( pc->path == 4 )
          n_low = TOP, n_high = ~0ull;
        m_low = (n_low >> z) + ((n_low & ((1ull << z) - 1)) != 0), m_high = n_high >> z;
        if ( m_low < (TOP >> z) )
          m_low = TOP >> z;
        if ( z && m_high > (TOP >> (z - 1)) - 1 )
          m_high = (TOP >> (z - 1)) - 1;
        if ( m_low > m_high || !m_low )
          continue;
        /* q = floor(X / Dm) in [m_low, m_high] */
        y_high = quotient_of(x_high, x_low, m_low);
        if ( m_high != ~0ull && x_high >= m_high + 1 )
          continue;   /* (X / (m_high + 1) of 2^64 or more: no Dm) */
        y_low = m_high == ~0ull ? 1 : quotient_of(x_high, x_low, m_high + 1) + 1;
        if ( y_low < floor_dm )
          y_low = floor_dm;
        if ( y_low > y_high )
          continue;
        /* the exponent: e = ne - de - z */
        de_low = ne - (pc->path == 2 ? e : pc->e_high) - z, de_high = ne - (pc->path == 2 ? e : pc->e_low) - z;
        n = boxes_of(boxes, n, max, sign, y_low, y_high, de_low, de_high);
      }
  }
  return n;
}

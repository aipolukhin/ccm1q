/* Inverse of ccm_multiply_fp (0048fdef), from its code: both doubles decoded
   (ccm_decode_fp: a normal one's mantissa with the top bit and the exponent field less
   1023, a denormal one's at -1022, zero at 0, the 2047 field's mantissa without the top
   bit and the exponent 2047 itself), the signs' xor, the exponents' sum plus one, the
   high half of the mantissas' product (ccm_multiply_mantissas), the infinity and NaN
   flags cleared; encode_fp of that.  So for the result and the first double the second
   ones are the boxes (its sign, a range of exponent fields, a range of the 52 mantissa
   bits k) of the result's encode_fp pieces (inv_ccm_encode_fp): for a piece's
   normalized exponent e and shift z the product's high half lies in an interval, so the
   second mantissa does (the 128-bit by 64-bit division of ccm_multiply_mantissas'
   inverse), and its exponent is e + z - the first's - 1 (its field by decode).  The
   product is symmetric: the first given the second alike.  Their number (max at most). */
#include "ccm1q_raw.h"
#include "inverse.h"

#define TOP 0x8000000000000000ull

/* (high:low) / divisor for high < divisor (64 steps of long division) */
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

/* the y with high64(x * y) in [h_low, h_high]: [*low, *high], 0 when none */
static int factor_interval(unsigned long long x, unsigned long long h_low, unsigned long long h_high, unsigned long long *low, unsigned long long *high)
{
  unsigned long long r;
  if ( h_low >= x )
    return 0;
  *low = divide_128(h_low, 0, x, &r);
  if ( r && !++*low )
    return 0;
  *high = h_high >= x ? ~0ull : divide_128(h_high, ~0ull, x, &r);
  return *low <= *high;
}

static int box(InvFpBox *boxes, int n, int max, int sign, int field_low, int field_high, unsigned long long k_low, unsigned long long k_high)
{
  if ( n >= max || field_low > field_high || k_low > k_high )
    return n;
  boxes[n].sign = sign, boxes[n].field_low = field_low, boxes[n].field_high = field_high, boxes[n].k_low = k_low, boxes[n].k_high = k_high;
  return n + 1;
}

/* the second doubles whose mantissa Rm (decoded) lies in [y_low, y_high] and whose
   exponent lies in [re_low, re_high] */
static int boxes_of(InvFpBox *boxes, int n, int max, int sign, unsigned long long y_low, unsigned long long y_high, int re_low, int re_high)
{
  unsigned long long k_low, k_high;
  /* normal fields: Rm = 2^63 | k << 11, the exponent field - 1023 */
  if ( y_high >= TOP && re_high >= -1022 && re_low <= 1023 )
  {
    k_low = y_low <= TOP ? 0 : (y_low - TOP + 2047) >> 11, k_high = (y_high - TOP) >> 11;
    if ( k_high > 0xfffffffffffffull )
      k_high = 0xfffffffffffffull;
    n = box(boxes, n, max, sign, (re_low < -1022 ? -1022 : re_low) + 1023, (re_high > 1023 ? 1023 : re_high) + 1023, k_low, k_high);
  }
  /* field 0 (a mantissa: exponent -1022; none: 0) and field 2047 (exponent 2047): Rm = k << 11 */
  k_low = (y_low + 2047) >> 11, k_high = y_high >> 11;
  if ( k_high > 0xfffffffffffffull )
    k_high = 0xfffffffffffffull;
  if ( y_low <= 0xfffffffffffff800ull )
  {
    if ( re_low <= -1022 && re_high >= -1022 )
      n = box(boxes, n, max, sign, 0, 0, k_low ? k_low : 1, k_high);
    if ( re_low <= 0 && re_high >= 0 && !k_low )
      n = box(boxes, n, max, sign, 0, 0, 0, 0);
    if ( re_low <= 2047 && re_high >= 2047 )
      n = box(boxes, n, max, sign, 2047, 2047, k_low, k_high);
  }
  return n;
}

int inv_ccm_multiply_fp(const unsigned int *result, const unsigned int *first, InvFpBox *boxes, int max)
{
  static InvEncodeFpPiece pieces[96];
  unsigned int f = first[0] >> 20 & 0x7ff, sign_first = first[0] >> 31;
  unsigned long long mant = (unsigned long long)(first[0] & 0xfffff) << 32 | first[1], lm;
  int le, count = inv_ccm_encode_fp(result, pieces, 96), p, n = 0, z, e;
  if ( f == 2047 )
    lm = mant << 11, le = 2047;
  else if ( f )
    lm = TOP | mant << 11, le = (int)f - 1023;
  else
    lm = mant << 11, le = mant ? -1022 : 0;
  for ( p = 0; p < count; ++p )
  {
    const InvEncodeFpPiece *pc = &pieces[p];
    int sign = -1;
    if ( pc->flags_bits & pc->flags_care & 0xe )
      continue;   /* (the product has neither the infinity flag nor a NaN kind) */
    if ( pc->flags_care & 1 )
      sign = (int)((pc->flags_bits & 1) ^ sign_first);
    if ( pc->path == 0 )
    {
      /* no mantissa: x * y below 2^64 */
      unsigned long long y_high = lm ? ~0ull / lm : ~0ull;
      n = boxes_of(boxes, n, max, sign, 0, y_high, -32768, 32767);
      continue;
    }
    if ( pc->path != 1 && pc->path != 2 && pc->path != 4 )
      continue;
    if ( !lm )
      continue;
    for ( e = pc->e_low; e <= pc->e_high; e = pc->path == 2 ? e + 1 : pc->e_high + 1 )
      for ( z = 0; z < 64; ++z )
      {
        unsigned long long n_low = pc->n_low, n_high = pc->n_high, m_low, m_high, y_low, y_high;
        int re_low, re_high;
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
        /* the high half H: H << z in [n_low, n_high], H's leading zeros z */
        m_low = (n_low >> z) + ((n_low & ((1ull << z) - 1)) != 0), m_high = n_high >> z;
        if ( m_low < (TOP >> z) )
          m_low = TOP >> z;
        if ( z && m_high > (TOP >> (z - 1)) - 1 )
          m_high = (TOP >> (z - 1)) - 1;
        if ( m_low > m_high || !factor_interval(lm, m_low, m_high, &y_low, &y_high) )
          continue;
        /* the exponent: e = le + re + 1 - z (a piece's range of e; path 2 one at a time) */
        re_low = (pc->path == 2 ? e : pc->e_low) + z - le - 1, re_high = (pc->path == 2 ? e : pc->e_high) + z - le - 1;
        n = boxes_of(boxes, n, max, sign, y_low, y_high, re_low, re_high);
      }
  }
  return n;
}

int inv_ccm_multiply_fp_box_holds(const InvFpBox *box, const unsigned int *words)
{
  unsigned int field = words[0] >> 20 & 0x7ff;
  unsigned long long k = (unsigned long long)(words[0] & 0xfffff) << 32 | words[1];
  return (box->sign < 0 || (int)(words[0] >> 31) == box->sign) && (int)field >= box->field_low && (int)field <= box->field_high && k >= box->k_low && k <= box->k_high;
}

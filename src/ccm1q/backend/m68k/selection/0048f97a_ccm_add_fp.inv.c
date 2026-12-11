/* Inverse of ccm_add_fp (0048f97a), from its code: a zero first (nonzero) gives the second,
   a zero second the first; else both decoded (as in ccm_multiply_fp's inverse), the one of
   the smaller exponent (the first on equal ones) the left L, its mantissa shifted right by
   the exponents' difference (sds_shift: 0 from 64 on) at the right's exponent; equal signs:
   the 64-bit sum, a carry shifted back with the top bit and the exponent one up; different
   signs: the right's mantissa from the left's when it is not larger (L's sign), else the
   left's from the right's (the right's sign); the result keeps L's flags (its infinity and
   NaN bits) but that sign; encode_fp of it (S).  So for the result and the first double
   the second ones are boxes (as ccm_multiply_fp's) of the result's encode_fp pieces:
     the second the right (exponent be at least the first's ae; L the first): per shift z
       (and a carry at z 0) be = e + z - carry, the first's mantissa shifted by be - ae, and
       the second's in an interval: from the sum, or either difference;
     the second the left (be below ae; a finite one, L's flags 0): the result's exponent
       ae (+ a carry), so z = ae + carry - e, the shifted second in an interval, so the
       second's mantissa per difference d = 1..63; from 64 on any second;
     a zero mantissa S (the differences of equal mantissas) for the pieces without one;
     a zero second when the result is the first; the result itself for a zero first.
   Their number (max at most). */
#include "ccm1q_raw.h"
#include "inverse.h"

#define TOP 0x8000000000000000ull
#define KMAX 0xfffffffffffffull

typedef struct
{
  InvFpBox *boxes;
  int n, max;
} Boxes;

static void box(Boxes *b, int sign, int field_low, int field_high, unsigned long long k_low, unsigned long long k_high)
{
  if ( b->n >= b->max || field_low > field_high || k_low > k_high )
    return;
  b->boxes[b->n].sign = sign, b->boxes[b->n].field_low = field_low, b->boxes[b->n].field_high = field_high;
  b->boxes[b->n].k_low = k_low, b->boxes[b->n].k_high = k_high, ++b->n;
}

/* the second doubles (nonzero) of decode exponent be and decoded mantissa in [low, high] */
static void seconds(Boxes *b, int sign, int be, unsigned long long low, unsigned long long high)
{
  unsigned long long k_low, k_high;
  if ( low > high )
    return;
  if ( be >= -1022 && be <= 1023 && high >= TOP )
  {
    k_low = low <= TOP ? 0 : (low - TOP + 2047) >> 11, k_high = (high - TOP) >> 11;
    box(b, sign, be + 1023, be + 1023, k_low, k_high > KMAX ? KMAX : k_high);
  }
  if ( (be == -1022 || be == 2047) && low <= 0xfffffffffffff800ull && low < TOP )
  {
    k_low = (low + 2047) >> 11, k_high = (high > TOP - 1 ? TOP - 1 : high) >> 11;
    if ( be == -1022 && !k_low )
      k_low = 1;
    box(b, sign, be == 2047 ? 2047 : 0, be == 2047 ? 2047 : 0, k_low, k_high);
  }
}

/* S's mantissa with leading zeros z and S << z in [n_low, n_high] */
static int high_interval(unsigned long long n_low, unsigned long long n_high, int z, unsigned long long *low, unsigned long long *high)
{
  *low = (n_low >> z) + ((n_low & ((1ull << z) - 1)) != 0), *high = n_high >> z;
  if ( *low < (TOP >> z) )
    *low = TOP >> z;
  if ( z && *high > (TOP >> (z - 1)) - 1 )
    *high = (TOP >> (z - 1)) - 1;
  return *low <= *high;
}

/* y with x + y in [s_low, s_high] (no carry), or with 2^63 | ((x + y - 2^64) >> 1) there (a carry) */
static int addend(unsigned long long x, unsigned long long s_low, unsigned long long s_high, int carry, unsigned long long *low, unsigned long long *high)
{
  unsigned long long w_low, w_high;
  if ( !carry )
  {
    if ( s_high < x )
      return 0;
    *low = s_low > x ? s_low - x : 0, *high = s_high - x;
    return *low <= *high;
  }
  if ( s_high < TOP || !x )
    return 0;
  w_low = s_low <= TOP ? 0 : 2 * (s_low - TOP), w_high = 2 * (s_high - TOP) + 1;
  if ( w_high > x - 1 )
    w_high = x - 1;   /* (y below 2^64: w below x) */
  if ( w_low > w_high )
    return 0;
  *low = w_low + (0 - x), *high = w_high + (0 - x);
  return 1;
}

static void decoded(const unsigned int *w, unsigned long long *m, int *e)
{
  unsigned int f = w[0] >> 20 & 0x7ff;
  unsigned long long mant = (unsigned long long)(w[0] & 0xfffff) << 32 | w[1];
  if ( f == 2047 )
    *m = mant << 11, *e = 2047;
  else if ( f )
    *m = TOP | mant << 11, *e = (int)f - 1023;
  else
    *m = mant << 11, *e = mant ? -1022 : 0;
}

static unsigned int class_bits(const unsigned int *w)
{
  if ( (w[0] >> 20 & 0x7ff) != 2047 )
    return 0;
  if ( !(w[0] & 0xfffff) && !w[1] )
    return 2;
  return w[0] & 0x80000 ? 4 : 8;
}

static int sign_ok(const InvEncodeFpPiece *pc, int sign)
{
  return !(pc->flags_care & 1) || (int)(pc->flags_bits & 1) == sign;
}

static int class_ok(const InvEncodeFpPiece *pc, unsigned int bits)
{
  return (pc->flags_bits & pc->flags_care & 0xe) == (bits & pc->flags_care & 0xe);
}

/* the second the right: be from be_low to be_high (valid ones), S's mantissa in [s_low, s_high], carry */
static void as_right(Boxes *b, const InvEncodeFpPiece *pc, unsigned long long am, int ae, int sa, int be_low, int be_high, unsigned long long s_low,
                     unsigned long long s_high, int carry)
{
  int be;
  if ( be_low < ae )
    be_low = ae;
  for ( be = be_low < -1022 ? -1022 : be_low; be <= be_high && be <= 2047; be = be < 1023 ? be + 1 : be < 2047 ? 2047 : 2048 )
  {
    unsigned long long shifted = be - ae >= 64 ? 0 : am >> (be - ae), low, high;
    if ( be < be_low )
      continue;
    if ( sign_ok(pc, sa) && addend(shifted, s_low, s_high, carry, &low, &high) )
      seconds(b, sa, be, low, high);
    if ( carry )
      continue;
    /* different signs: shifted - bm (the first's sign), bm - shifted (the second's) */
    if ( sign_ok(pc, sa) && s_low <= shifted )
      seconds(b, !sa, be, shifted - (s_high < shifted ? s_high : shifted), shifted - s_low);
    if ( sign_ok(pc, !sa) && s_low <= ~0ull - shifted )
      seconds(b, !sa, be, shifted + s_low, s_high > ~0ull - shifted ? ~0ull : shifted + s_high);
  }
}

/* the second the left: the shifted second in [y_low, y_high] of sign sb */
static void as_left(Boxes *b, int ae, int sb, unsigned long long y_low, unsigned long long y_high)
{
  int d;
  for ( d = 1; d < 64; ++d )
  {
    int be = ae - d;
    if ( be < -1022 )
      break;
    if ( y_low >> (64 - d) )
      continue;
    seconds(b, sb, be, y_low << d, (y_high + 1) >> (64 - d) || y_high == ~0ull ? ~0ull : ((y_high + 1) << d) - 1);
  }
  /* from 64 on: the shifted second 0, any second of such an exponent */
  if ( !y_low && ae - 64 >= -1022 )
  {
    box(b, sb, 1, ae - 64 + 1023 > 2046 ? 2046 : ae - 64 + 1023, 0, KMAX);
    box(b, sb, 0, 0, 1, KMAX);
  }
}

int inv_ccm_add_fp(const unsigned int *result, const unsigned int *first, InvFpBox *boxes, int max)
{
  static InvEncodeFpPiece pieces[96];
  unsigned long long am, s_low, s_high, low, high, k_result = (unsigned long long)(result[0] & 0xfffff) << 32 | result[1];
  int ae, count, p, z, c, sa = (int)(first[0] >> 31);
  unsigned int a_class = class_bits(first);
  Boxes b;
  b.boxes = boxes, b.n = 0, b.max = max;
  if ( !(first[0] & 0x7fffffff) && !first[1] )
  {
    box(&b, (int)(result[0] >> 31), (int)(result[0] >> 20 & 0x7ff), (int)(result[0] >> 20 & 0x7ff), k_result, k_result);
    return b.n;
  }
  if ( result[0] == first[0] && result[1] == first[1] )
    box(&b, -1, 0, 0, 0, 0);   /* (a zero second) */
  decoded(first, &am, &ae);
  count = inv_ccm_encode_fp(result, pieces, 96);
  for ( p = 0; p < count; ++p )
  {
    const InvEncodeFpPiece *pc = &pieces[p];
    int e, step = pc->path == 2;
    if ( pc->path == 0 )
    {
      /* a zero mantissa: the sum of two zero mantissas (an infinity's), or equal ones of
         different signs (the right's not larger: L's sign) */
      int be;
      if ( class_ok(pc, a_class) && sign_ok(pc, sa) )
        for ( be = ae < -1022 ? -1022 : ae; be <= 2047; be = be < 1023 ? be + 1 : be < 2047 ? 2047 : 2048 )
        {
          unsigned long long shifted = be - ae >= 64 ? 0 : am >> (be - ae);
          if ( !shifted )
            seconds(&b, sa, be, 0, 0);
          seconds(&b, !sa, be, shifted, shifted);
        }
      if ( class_ok(pc, 0) )
      {
        if ( !am && sign_ok(pc, sa) )
          as_left(&b, ae, sa, 0, 0);
        if ( sign_ok(pc, !sa) )
          as_left(&b, ae, !sa, am, am);   /* (the shifted second equal to the first: L's sign, the second's) */
      }
      continue;
    }
    if ( pc->path == 3 )
    {
      /* any mantissa (L's infinity flag: L the first): every right second by the signs */
      int be;
      if ( class_ok(pc, a_class) )
        for ( be = ae < -1022 ? -1022 : ae; be <= 2047; be = be < 1023 ? be + 1 : be < 2047 ? 2047 : 2048 )
        {
          unsigned long long shifted = be - ae >= 64 ? 0 : am >> (be - ae);
          if ( sign_ok(pc, sa) )
            seconds(&b, sa, be, 0, ~0ull), seconds(&b, !sa, be, 0, shifted);
          if ( sign_ok(pc, !sa) && shifted != ~0ull )
            seconds(&b, !sa, be, shifted + 1, ~0ull);
        }
      continue;
    }
    if ( pc->path != 1 && pc->path != 2 && pc->path != 4 && pc->path != 5 )
      continue;
    for ( e = pc->e_low; e <= pc->e_high; e = step ? e + 1 : pc->e_high + 1 )
    {
      unsigned long long n_low = pc->n_low, n_high = pc->n_high;
      int half;
      for ( half = 0; half < (pc->path == 5 ? 2 : 1); ++half )
      {
      if ( pc->path == 5 )
      {
        /* N's care bits fixed, bit 62 either way, the low 11 bits any: two intervals */
        n_low = (pc->n_bits & ~(1ull << 62)) | (unsigned long long)half << 62, n_high = n_low | 0x7ff;
      }
      int e_low = step ? e : pc->e_low, e_high = step ? e : pc->e_high;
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
      for ( z = 0; z < 64; ++z )
        for ( c = 0; c < 2; ++c )
        {
          int ee;
          if ( (c && z) || !high_interval(n_low, n_high, z, &s_low, &s_high) )
            continue;
          if ( class_ok(pc, a_class) )
            as_right(&b, pc, am, ae, sa, e_low + z - c, e_high + z - c, s_low, s_high, c);
          /* the second the left: S's exponent ae + c, its normalized one ae + c - z */
          ee = ae + c - z;
          if ( ee < e_low || ee > e_high || !class_ok(pc, 0) )
            continue;
          if ( sign_ok(pc, sa) && addend(am, s_low, s_high, c, &low, &high) )
            as_left(&b, ae, sa, low, high);
          if ( c )
            continue;
          /* different signs: shifted - am (the second's sign), am - shifted (the first's) */
          if ( sign_ok(pc, !sa) && s_low <= ~0ull - am )
            as_left(&b, ae, !sa, am + s_low, s_high > ~0ull - am ? ~0ull : am + s_high);
          if ( sign_ok(pc, sa) && s_low < am )
            as_left(&b, ae, !sa, am - (s_high < am ? s_high : am), am - s_low < am ? am - s_low : am - 1);
        }
      }
    }
  }
  return b.n;
}

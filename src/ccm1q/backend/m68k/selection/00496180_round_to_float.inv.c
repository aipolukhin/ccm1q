/* Inverse of round_to_float (00496180), from its code: with a hi word 0 the exponent 0;
   else (normalize32: a hi word without its top bit shifted up, the exponent down by its
   leading zeros) below exponent -126 by more
   than 31 the hi word and exponent 0, by s = 1..31 the hi word shifted right by s
   (shift_word_right) at -126; up to 127 the hi word rounded to 24 bits (+128, a tie on 0x80
   to even by bit 8; a carry out of 32 bits shifted back with the top bit and the exponent one
   up, so 0x80000000 from 0xffffff80 and above one exponent below; at 127 with 0xffffff80 the
   infinity flag, above it the carry to 128 sets it too); a rounded hi 0 the exponent 0; above
   127 the infinity flag; then encode_scalar.  So a float gives the records: per
   encode_scalar's family of the rounded record, the rounded hi words' round preimages (pieces:
   the upper block, the lower block or its tie-less part, the upper tie), the carries, at -126
   the shifted ones (hi >> s within a piece: the exponent -126 - s, s from the piece's leading
   bits, the low s bits free), the 127 overflow records, the records above 127 (the infinity
   flag any), the zero hi word, the tiny exponents and the shifts that round to 0, the unnormalized
   hi words at -158 and below (above it not modelled; lo is never read): families, their
   number. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int put(InvEncodeFamily *out, int n, int max, unsigned int flags_care, unsigned int flags_bits, unsigned int hi_care, unsigned int hi_bits, int low, int high,
               int nonzero)
{
  if ( n >= max || low > high )
    return n;
  out[n].flags_care = flags_care, out[n].flags_bits = flags_bits, out[n].hi_care = hi_care, out[n].hi_bits = hi_bits;
  out[n].lo_care = 0, out[n].lo_bits = 0, out[n].exponent_low = low, out[n].exponent_high = high, out[n].nonzero = nonzero;
  return n + 1;
}

/* the hi words rounding to h (low byte 0), as care/bits pieces: normalized (top bit set: a
   lower block only above 0x80000000, no tie above 0xffffff00) or shifted (below 2^31: a lower
   block from 256) */
static int round_pieces(unsigned int h, int shifted, unsigned int *care, unsigned int *bits)
{
  int n = 0, even = !(h >> 8 & 1);
  care[n] = 0xffffff80u, bits[n++] = h;   /* h .. h + 127 */
  if ( shifted ? h >= 0x100u : h > 0x80000000u )
  {
    if ( even )
      care[n] = 0xffffff80u, bits[n++] = h - 128;   /* h - 128 .. h - 1 */
    else
    {
      static const unsigned int low[7][2] = {{0x81, 0xff}, {0x82, 0xfe}, {0x84, 0xfc}, {0x88, 0xf8}, {0x90, 0xf0}, {0xa0, 0xe0}, {0xc0, 0xc0}};
      int k;
      for ( k = 0; k < 7; ++k )
        care[n] = 0xffffff00u | low[k][1], bits[n++] = (h - 256) | low[k][0];
    }
  }
  if ( even && (shifted || h != 0xffffff00u) )
    care[n] = 0xffffffffu, bits[n++] = h + 128;
  return n;
}

static int msb(unsigned int v)
{
  return 31 - __builtin_clz(v);
}

/* the records below -126 whose hi >> s (s = 1..31) rounds to h at -126: each piece of h's
   preimages below 2^31 within the s whose leading bit 31 - s its values have, shifted back */
static int shifted_pieces(InvEncodeFamily *out, int n, int max, unsigned int flags_care, unsigned int flags_bits, unsigned int h)
{
  unsigned int care[12], bits[12];
  int p = round_pieces(h, 1, care, bits), q, s;
  for ( q = 0; q < p; ++q )
  {
    unsigned int low = bits[q], high = bits[q] | ~care[q];
    int s_low, s_high;
    if ( low >> 31 )
      continue;   /* (hi >> s is below 2^31) */
    if ( high >> 31 )
      high = 0x7fffffffu;
    s_low = 31 - msb(high), s_high = low ? 31 - msb(low) : 31;
    for ( s = s_low < 1 ? 1 : s_low; s <= s_high; ++s )   /* (the leading-bit classes of hi >> s, not its values) */
    {
      unsigned int top = 1u << (31 - s), above = ~((top << 1) - 1);
      if ( (bits[q] & care[q] & above) || ((care[q] & top) && !(bits[q] & top)) )
        continue;
      n = put(out, n, max, flags_care, flags_bits, (care[q] | above | top) << s, (bits[q] | top) << s, -126 - s, -126 - s, 0);
    }
  }
  return n;
}

int inv_round_to_float(unsigned int word, InvEncodeFamily *out, int max)
{
  InvEncodeFamily f[8];
  int c = inv_ccm1q_encode_scalar(word, f), k, n = 0;
  for ( k = 0; k < c; ++k )
  {
    unsigned int flags_care = f[k].flags_care & ~2u, inf = f[k].flags_care & 2 ? f[k].flags_bits & 2 : 0, free_bits, sub;
    int low = f[k].exponent_low < -126 ? -126 : f[k].exponent_low, high = f[k].exponent_high > 127 ? 127 : f[k].exponent_high;
    /* rounded records: the hi word's free bits within 31..8 taken each way */
    free_bits = ~f[k].hi_care & 0xffffff00u & 0x7fffffffu;
    if ( !inf && (f[k].hi_care & 0x80000000u ? f[k].hi_bits >> 31 : 1) )
    {
      sub = 0;
      do
      {
        unsigned int h = (f[k].hi_bits & ~free_bits & 0x7fffff00u) | sub | 0x80000000u, care[12], bits[12];
        int p = round_pieces(h, 0, care, bits), q;
        for ( q = 0; q < p; ++q )
          n = put(out, n, max, f[k].flags_care, f[k].flags_bits, care[q], bits[q], low, high, 0);   /* (the flags kept) */
        sub = (sub - free_bits) & free_bits;
      } while ( sub );
    }
    /* the carry: 0x80000000 at an exponent from 0xffffff80 and above one below (a number at
       most 127; a NaN kind any, the flag not read) */
    if ( !inf && !((0x80000000u ^ f[k].hi_bits) & f[k].hi_care & 0xffffff00u) )
    {
      int top = f[k].flags_care & 2 ? 127 : 128, el = f[k].exponent_low < -125 ? -125 : f[k].exponent_low, eh = f[k].exponent_high > top ? top : f[k].exponent_high;
      n = put(out, n, max, f[k].flags_care, f[k].flags_bits, 0xffffff80u, 0xffffff80u, el - 1, eh - 1, 0);
    }
    /* below -126: the shifted records rounding at -126 to the family's hi words (a number's
       hi 0 is the zero word's, below) */
    if ( !inf && f[k].exponent_low <= -126 && f[k].exponent_high >= -126 )
    {
      int number = (f[k].flags_care & 0xc) == 0xc && !(f[k].flags_bits & 0xc);
      unsigned int free_top = ~f[k].hi_care & 0xffffff00u, part = 0;
      do
      {
        unsigned int h = (f[k].hi_bits & ~free_top & 0xffffff00u) | part;
        if ( (!(h >> 31) || h == 0x80000000u) && (h || !number) )
          n = shifted_pieces(out, n, max, f[k].flags_care, f[k].flags_bits, h);
        part = (part - free_top) & free_top;
      } while ( part );
    }
    if ( f[k].flags_care & 2 && inf )
    {
      /* the infinity flag set by the call: at 127 from 0xffffff80 up (the tie, or the carry to
         128), or above 127 */
      n = put(out, n, max, flags_care & ~2u, f[k].flags_bits & flags_care & ~2u, 0xffffff80u, 0xffffff80u, 127, 127, 0);
      n = put(out, n, max, flags_care & ~2u, f[k].flags_bits & flags_care & ~2u, (f[k].hi_care & 0x7fffff00u) | 0x80000000u,
              (f[k].hi_bits & 0x7fffff00u) | 0x80000000u, 128, 32767, 0);
    }
    else if ( !(f[k].flags_care & 2) )
    {
      /* NaN families (the flag free): the overflow paths keep their hi word */
      n = put(out, n, max, flags_care, f[k].flags_bits & flags_care, 0xffffffffu, 0xffffff80u, 127, 127, 0);
      n = put(out, n, max, flags_care, f[k].flags_bits & flags_care, f[k].hi_care | 0x80000000u, f[k].hi_bits | 0x80000000u, 128, 32767, 0);
    }
    /* the zero hi word (any exponent), the tiny exponents (any top-bit hi word), the shifted
       records rounding to 0 at -126 (their exponent 0 after: the sign dropped) */
    if ( !f[k].hi_bits && !f[k].nonzero && f[k].exponent_low <= 0 && f[k].exponent_high >= 0 )
    {
      n = put(out, n, max, f[k].flags_care, f[k].flags_bits, 0xffffffffu, 0, -32768, 32767, 0);
      n = put(out, n, max, f[k].flags_care, f[k].flags_bits, 0x80000000u, 0x80000000u, -32768, -158, 0);
      n = shifted_pieces(out, n, max, f[k].flags_care, f[k].flags_bits, 0);
      /* a nonzero hi word without its top bit (normalize32 shifts it up by its leading zeros,
         the exponent down as much): at -158 and below always the tiny path (exponents above
         -158 with such a hi word: not modelled) */
      n = put(out, n, max, f[k].flags_care, f[k].flags_bits, 0x80000000u, 0, -32768, -158, 2);
    }
  }
  return n;
}

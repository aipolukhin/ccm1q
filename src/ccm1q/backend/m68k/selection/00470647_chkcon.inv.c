/* Inverse of chkcon (00470647), from its switch: per constraint kind a constant test —
   equal to 0, 1, 2, 3, 4, 8, 16, 32 or not 0; the class-adjusted constant
   (ccm_adjust_constant_bits) -1, -2, -4, -8 or in -8..-1; constant_fits_width or
   fits_signed at a width (two of them at the constant and +4 / +8); 1..8, 1..16, 1..32;
   a single bit of a byte/word part or of the word in a range, or of its complement.  So a
   kind, the header's class size and a value give the constants as pieces (care/bits, or
   signed intervals; their union, or its complement for 0): their number, -1 for an
   unknown kind (an internal error). */
#include "ccm1q_raw.h"
#include "inverse.h"

static int mask_piece(InvConstantSet *s, unsigned int care, unsigned int bits)
{
  InvConstantPiece *p = &s->piece[s->count++];
  p->interval = 0, p->care = care, p->bits = bits;
  return 1;
}

static int interval_piece(InvConstantSet *s, long long low, long long high)
{
  InvConstantPiece *p = &s->piece[s->count++];
  p->interval = 1, p->low = low, p->high = high;
  return 1;
}

static void bits_pieces(InvConstantSet *s, unsigned int care, int low_bit, int high_bit, int complement_word)
{
  int k;
  for ( k = low_bit; k < high_bit; ++k )
    mask_piece(s, care, complement_word ? ~(1u << k) & care : 1u << k);
}

static void adjusted_pieces(InvConstantSet *s, int size, int low, int high)
{
  int t;
  unsigned int care, bits;
  for ( t = low; t <= high; ++t )
    if ( inv_ccm_adjust_constant_bits((unsigned int)t, size, &care, &bits) )
      mask_piece(s, care, bits);
}

int inv_chkcon(int kind, int class_size, int value, InvConstantSet *s)
{
  static const int equal[10] = {0, 0, 0, 1, 2, 3, 4, 8, 16, 32};
  int low, high, low2, high2;
  s->count = 0, s->complement = !value;
  if ( kind == 1 || (kind >= 3 && kind <= 9) )
    return mask_piece(s, 0xffffffffu, (unsigned int)equal[kind]), s->count;
  if ( kind == 2 )
    return s->complement = !s->complement, mask_piece(s, 0xffffffffu, 0), s->count;
  if ( kind >= 10 && kind <= 13 )
    return adjusted_pieces(s, class_size, -(1 << (kind - 10)), -(1 << (kind - 10))), s->count;
  switch ( kind )
  {
    case 14: inv_constant_fits_width(8, &low, &high); return interval_piece(s, low, high);
    case 15: inv_fits_signed(8, &low, &high); return interval_piece(s, low, high);
    case 16: inv_constant_fits_width(16, &low, &high); return interval_piece(s, low, high);
    case 17: inv_fits_signed(16, &low, &high); return interval_piece(s, low, high);
    case 18: inv_constant_fits_width(32, &low, &high); return interval_piece(s, low, high);
    case 19: case 20: case 21: case 22:
    {
      int width = kind <= 20 ? 8 : 16, offset = kind % 2 ? 4 : 8;
      inv_fits_signed(width, &low, &high), inv_fits_signed(width, &low2, &high2);
      /* both the constant and constant + offset (32-bit wrap aside) */
      return interval_piece(s, low > (long long)low2 - offset ? low : (long long)low2 - offset, high < (long long)high2 - offset ? high : (long long)high2 - offset);
    }
    case 23: return interval_piece(s, 1, 8);
    case 25: return interval_piece(s, 1, 16);
    case 26: return interval_piece(s, 1, 32);
    case 24: adjusted_pieces(s, class_size, -8, -1); return s->count;
    case 31: bits_pieces(s, 0xff, 0, 8, 0); return s->count;
    case 32: bits_pieces(s, 0xffff, 0, 16, 0); return s->count;
    case 33: bits_pieces(s, 0xffff, 0, 8, 0); return s->count;
    case 34: bits_pieces(s, 0xffff, 8, 16, 0); return s->count;
    case 35: bits_pieces(s, 0xffffffffu, 0, 32, 0); return s->count;
    case 36: case 37: case 38: case 39: bits_pieces(s, 0xffffffffu, 8 * (kind - 36), 8 * (kind - 35), 0); return s->count;
    case 40: bits_pieces(s, 0xff, 0, 8, 1); return s->count;
    case 41: bits_pieces(s, 0xffff, 0, 16, 1); return s->count;
    case 42: bits_pieces(s, 0xffff, 0, 8, 1); return s->count;
    case 43: bits_pieces(s, 0xffff, 8, 16, 1); return s->count;
    case 44: bits_pieces(s, 0xffffffffu, 0, 32, 1); return s->count;
    case 45: case 46: case 47: case 48: bits_pieces(s, 0xffffffffu, 8 * (kind - 45), 8 * (kind - 44), 1); return s->count;
    case 49: case 50: case 51: inv_fits_signed(56 - kind, &low, &high); return interval_piece(s, low, high);
  }
  return -1;
}

int inv_chkcon_constant_set_has(const InvConstantSet *s, int constant)
{
  int k, in = 0;
  for ( k = 0; k < s->count && !in; ++k )
    in = s->piece[k].interval ? constant >= s->piece[k].low && constant <= s->piece[k].high
                              : ((unsigned int)constant & s->piece[k].care) == s->piece[k].bits;
  return in != s->complement;
}

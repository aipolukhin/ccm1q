/* Inverse of bit_field_kind_code (00486dfd), from its code: the mode word's low byte (the
   field's width) against the char, short, int widths: below char 2, char 2 | the unsigned
   bit (0x20 of the kind qualifiers), below short 3, short 3 | bit, below int 4, from int
   4 | bit.  So a code gives the widths and the bit: up to two (width range, bit) pairs
   (the bit -1: any). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short char_width_field __asm__("DAT_004bdb84");
extern short short_width_field __asm__("DAT_004bdb86");
extern short int_width_field __asm__("DAT_004bdb88");

static int pair(InvFieldWidths *p, int low, int high, int bit)
{
  if ( low > high )
    return 0;
  p->low = low, p->high = high, p->unsigned_bit = bit;
  return 1;
}

int inv_bit_field_kind_code(int code, InvFieldWidths *pairs)
{
  int c = char_width_field, s = short_width_field, i = int_width_field, n = 0, base = code & ~0x20, bit = code & 0x20;
  /* the widths are a byte: 0..255 */
  if ( base == 2 )
  {
    if ( !bit )
      n += pair(&pairs[n], 0, c - 1, -1);
    if ( c >= 0 && c <= 255 )
      n += pair(&pairs[n], c, c, bit ? 0x20 : 0);
  }
  else if ( base == 3 )
  {
    if ( !bit )
      n += pair(&pairs[n], c + 1 > 0 ? c + 1 : 0, s - 1, -1);
    if ( s > c && s >= 0 && s <= 255 )
      n += pair(&pairs[n], s, s, bit ? 0x20 : 0);
  }
  else if ( base == 4 )
  {
    int low = (s > c ? s : c) + 1;
    if ( !bit )
      n += pair(&pairs[n], low > 0 ? low : 0, i - 1, -1);
    n += pair(&pairs[n], i > low - 1 ? i : low, 255, bit ? 0x20 : 0);
  }
  return n;
}

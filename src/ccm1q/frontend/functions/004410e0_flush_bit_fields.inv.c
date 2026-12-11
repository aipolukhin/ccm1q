/* Inverse of flush_bit_fields (004410e0), from its code: with pending bits (the byte *bits,
   signed) a storage unit of the smallest kind holding them (2 char, 3 short, else 4 int, by
   the widths DAT_004bdb84 and DAT_004bdb86 in bits) allocated (allocate_member_offset of a
   header of that kind, the mode, no context); each pending member (*pending, by +0, while
   of class 98) gets the unit's offset at +4 and is taken off, and unless the unit's width
   (DAT_004bdb80) is 1 its type's entry 0 the width with its mode word's (ccm_header_mode_word
   of +0x18) second and third bytes (set_derivation); then the pending list none, the bits 0,
   the value the bits' address; without bits nothing, the value 0.  So the pending head and
   the bits before and the trace of those calls are a member when the replay gives the
   calls and the state now (inv_flush_bit_fields_member: 1, or 0); each call's effects are
   its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
extern short char_width_bits __asm__("DAT_004bdb84");
extern short short_width_bits __asm__("DAT_004bdb86");
extern short type_widths_bits[16] __asm__("DAT_004bdb80");
int inv_flush_bit_fields_member(const unsigned int *const *pending, const int *count, const unsigned char *bits, int mode, const unsigned int *head_before, int bits_before,
                                const unsigned char *value, const InvDriverCall *calls, int n)
{
  const unsigned int *member;
  int kind = 2, at = 0, width;
  unsigned int offset;
  signed char b = (signed char)bits_before;
  if ( !b )
    return !n && !value;
  if ( 8 * char_width_bits < b )
  {
    kind = 3;
    if ( 8 * short_width_bits < b )
      kind = 4;
  }
  if ( at >= n || calls[at].kind != INV_DRIVER_ALLOCATE_OFFSET || calls[at].a != (unsigned int)count || (int)calls[at].c != mode || calls[at].d )
    return 0;
  offset = calls[at++].value;
  width = type_widths_bits[kind];
  for ( member = head_before; member && ((const unsigned char *)member)[20] == 98; member = (const unsigned int *)member[0] )
  {
    if ( member[1] != offset )
      return 0;
    if ( width != 1 )
    {
      unsigned int mode_word;
      if ( at + 2 > n || calls[at].kind != INV_DRIVER_MODE_WORD || calls[at].a != (unsigned int)(member + 6) )
        return 0;
      mode_word = calls[at++].value;
      if ( calls[at].kind != INV_DRIVER_SET_DERIVATION || calls[at].a != (unsigned int)(member + 6) || calls[at].b || calls[at].c
           || calls[at].d != ((unsigned int)width | (mode_word & 0xff00u) | (mode_word & 0xff0000u)) )
        return 0;
      ++at;
    }
  }
  return at == n && !*pending && !*bits && value == bits;
}

/* Inverse of choose_narrow_shift (0047a2dd), from its code: the cost table row of the
   operand's size (shift_cost_rows + 108 * (backend_type_size_bytes / 2)) into *row; the
   operand's mask record (+0x34's +4, or +0x2c for the second) below the row's limit (byte 0
   under opt_25, else byte 1) chooses nothing; else narrow_shifted_width of its mask (+0x1c)
   to the width (+0x56) unshifted and shifted by the record's shift (+0x24): the shifted one
   narrower than both the unshifted and the width chooses that shift and width, else the
   unshifted one narrower than the width that width with no shift, else nothing (out: the
   shift, 256 / 0x10000 for a byte / word, 1 / 2); a shift adds the row's shift costs (+4,
   +8 for a shift of 1..8, 16 or 24 and more, else +0x0c, +0x10) to the two sums, a width the
   row's +0x14, +0x18 and the row becomes that width's; the value the shift.  So the trace
   (the size, the widths) gives the choice, the row and the sums' increments: the sums
   before are the sums after less them (inv_choose_narrow_shift: 1 with them in before[2],
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char shift_cost_rows_narrow[] __asm__("DAT_004a48e0");
extern char opt_25_narrow __asm__("DAT_004be665");
int inv_choose_narrow_shift(const unsigned char *operand, const unsigned int *first_sum, const unsigned int *second_sum, const unsigned char *row, int second,
                            const int *out, int value, const InvDriverCall *calls, int count, unsigned int *before)
{
  const unsigned char *owner = *(const unsigned char *const *)(operand + 52), *mask = owner + (second ? 44 : 4), *first_row;
  const unsigned int *words;
  int want[3] = {0, 0, 0}, k = 1, width = (signed char)owner[86], shift, unshifted, shifted;
  unsigned int limit, add_first = 0, add_second = 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_TYPE_SIZE || calls[0].a != *(const unsigned int *)(operand + 48) )
    return 0;
  first_row = shift_cost_rows_narrow + 108 * ((int)calls[0].value / 2);
  limit = opt_25_narrow ? first_row[0] : first_row[1];
  if ( *(const unsigned int *)(mask + 16) >= limit )
  {
    if ( count != 3 || calls[1].kind != INV_DRIVER_NARROW_WIDTH || calls[2].kind != INV_DRIVER_NARROW_WIDTH )
      return 0;
    shift = (signed char)mask[36];
    if ( calls[1].a != *(const unsigned int *)(mask + 28) || (int)calls[1].b != width || calls[1].c || calls[2].a != calls[1].a || (int)calls[2].b != width
         || (int)calls[2].c != shift )
      return 0;
    unshifted = (signed char)calls[1].value, shifted = (signed char)calls[2].value, k = 3;
    if ( shifted < unshifted && width > shifted )
      want[0] = shift, want[1] = shifted == 8 ? 256 : 0x10000, want[2] = shifted == 8 ? 1 : 2;
    else if ( width > unshifted )
      want[1] = unshifted == 8 ? 256 : 0x10000, want[2] = unshifted == 8 ? 1 : 2;
  }
  if ( k != count || out[0] != want[0] || out[1] != want[1] || out[2] != want[2] || value != want[0] )
    return 0;
  words = (const unsigned int *)first_row;
  if ( want[0] )
  {
    int s = want[0], cheap = s <= 8 || s == 16 || s >= 24;
    add_second += words[cheap ? 1 : 3], add_first += words[cheap ? 2 : 4];
  }
  if ( want[1] )
    add_second += words[5], add_first += words[6];
  if ( row != (want[1] ? shift_cost_rows_narrow + 108 * want[2] - 108 : first_row) )
    return 0;
  before[0] = *first_sum - add_first, before[1] = *second_sum - add_second;
  return 1;
}

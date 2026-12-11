/* Inverse of choose_offset_shift (0047a83f), from its code: the cost table row of the
   operand's size (shift_cost_rows + 108 * (backend_type_size_bytes / 2)) into *row; out[2],
   out[3] the record's (+0x34's +0x2c) pair (+0x14, +0x18 for the second, else +8, +0x0c);
   for a fixed choice: the larger of the two shifts (+0x24, +0x25; the second's equal one
   when out[2] is negative) chooses out[0] 1 / 0 and that shift, out[3] less out[2] and both
   shifted by it (out[2] only for 0); else the first of the five offset_pair_width costs
   (none, the base, the first shift, base and first, base and second) at its minimum
   (first_minimum_of_five) chooses the case; a shift adds the row's shift costs (+4, +8 for
   1..8, 16 or 24 and more, else +0x0c, +0x10), out[2] the row's +0x1c, +0x20, always +0x14,
   +0x18; the value the shift.  So the trace (the size, the five widths and the minimum)
   gives out[] and the increments: the sums before are the sums after less them
   (inv_choose_offset_shift: 1 with them in before[2], 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char shift_cost_rows_offset[] __asm__("DAT_004a48e0");
int inv_choose_offset_shift(const unsigned char *operand, const unsigned int *first_sum, const unsigned int *second_sum, const unsigned char *const *row,
                            int second, int fixed, const int *out, int value, const InvDriverCall *calls, int count, unsigned int *before)
{
  const unsigned char *record = *(const unsigned char *const *)(operand + 52) + 44, *table;
  const unsigned int *words;
  unsigned int want[4];   /* (the out words are unsigned: their shifts logical) */
  int s1 = (signed char)record[36], s2 = (signed char)record[37], k = 1, j;
  unsigned int add_first = 0, add_second = 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_TYPE_SIZE || calls[0].a != *(const unsigned int *)(operand + 48) )
    return 0;
  table = shift_cost_rows_offset + 108 * ((int)calls[0].value / 2);
  want[0] = want[1] = 0;
  want[2] = *(const unsigned int *)(record + (second ? 20 : 8)), want[3] = *(const unsigned int *)(record + (second ? 24 : 12));
  if ( fixed )
  {
    if ( s1 < s2 || (second && s1 == s2 && (int)want[2] < 0) )
      want[0] = 1, want[1] = (unsigned int)s2;
    else
      want[1] = (unsigned int)s1;
    want[3] -= want[2];
    if ( want[1] )
    {
      want[3] >>= (unsigned char)want[1];
      if ( !want[0] )
        want[2] >>= (unsigned char)want[1];
    }
  }
  else
  {
    const unsigned int bases[5] = {0, want[2], 0, want[2], want[2]};
    const int shifts[5] = {0, 0, s1, s1, s2};
    int widths[5];
    unsigned int first = want[2];
    if ( count < 7 )
      return 0;
    for ( j = 0; j < 5; ++j )   /* (the five widths, in the code's order) */
    {
      const InvDriverCall *c = &calls[1 + j];
      if ( c->kind != INV_DRIVER_PAIR_WIDTH || c->a != first || c->b != want[3] || c->c != bases[j] || (int)c->d != shifts[j] )
        return 0;
      widths[j] = (int)c->value;
    }
    if ( calls[6].kind != INV_DRIVER_MIN5 || !inv_first_minimum_of_five_holds(widths, (int)calls[6].value) )
      return 0;
    k = 7;
    switch ( (int)calls[6].value )
    {
      case 1: want[2] = 0, want[3] = *(const unsigned int *)(record + 12); break;
      case 2: want[3] -= want[2]; break;
      case 3: want[1] = (unsigned int)s1, want[2] = 0, want[3] = *(const unsigned int *)(record + 12) >> (unsigned char)s1; break;
      case 4: want[1] = (unsigned int)s1, want[3] = (want[3] - want[2]) >> (unsigned char)s1, want[2] >>= (unsigned char)s1; break;
      case 5: want[0] = 1, want[1] = (unsigned int)s2, want[3] = (want[3] - want[2]) >> (unsigned char)s2; break;
      default: break;
    }
  }
  if ( k != count || *row != table )
    return 0;
  for ( j = 0; j < 4; ++j )
    if ( (unsigned int)out[j] != want[j] )
      return 0;
  if ( (unsigned int)value != want[1] )
    return 0;
  words = (const unsigned int *)table;
  if ( want[1] )
  {
    unsigned int s = want[1];
    int cheap = s <= 8 || s == 16 || s >= 24;
    add_second += words[cheap ? 1 : 3], add_first += words[cheap ? 2 : 4];
  }
  if ( want[2] )
    add_second += words[7], add_first += words[8];
  add_second += words[5], add_first += words[6];
  before[0] = *first_sum - add_first, before[1] = *second_sum - add_second;
  return 1;
}

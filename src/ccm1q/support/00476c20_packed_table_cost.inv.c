/* Inverse of packed_table_cost (00476c20), from its code: both sums cleared,
   choose_narrow_shift of the operand (its second record) adding its costs and giving its
   row and shift; the table's entries (+0x3c) less one for each pair of neighbours (the chunk
   iterators) whose keys step by 1 << shift with the same target while more than two are
   left; the second sum the row's +0x44 and +0x14 times three halves of that count, the first
   +0x18 times power_of_two's exponent of it, or the row's +0x50 when that is 0.  So the
   sums before are lost (any); the trace (the chooser's and power_of_two's pre-order records), the table walked
   by the iterators (forward accessors) and power_of_two's state (its inverse holds the
   count) give the sums after (inv_packed_table_cost_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int *__cdecl make_chunk_iterator_packed(unsigned int *iterator, const unsigned int *owner, unsigned int index) __asm__("FUN_0047a241");
extern unsigned int *__cdecl next_chunk_iterator_packed(unsigned int *next, const unsigned int *iterator) __asm__("FUN_0047a0e0");
extern int __cdecl chunk_entry_first_packed(const unsigned int *iterator) __asm__("FUN_0047a201");
extern int __cdecl chunk_entry_second_packed(const unsigned int *iterator) __asm__("FUN_0047a221");
extern int power_exponent_packed __asm__("DAT_004bb924");
int inv_packed_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum,
                                const InvDriverCall *calls, int count)
{
  const unsigned int *row;
  unsigned int current[4], next[4], left, low_high[2], at = 0, first_want;
  int shift, kind, low, high;
  if ( count != 2 || calls[0].kind != INV_DRIVER_CHOOSE_NARROW || calls[0].a != (unsigned int)operand || !(calls[0].e & 1)
       || calls[1].kind != INV_DRIVER_POWER_OF_TWO )   /* (power_of_two's record, batch 124) */
    return 0;
  row = (const unsigned int *)calls[0].b, shift = (int)calls[0].value;
  left = table[15];
  if ( left )
    memcpy(current, make_chunk_iterator_packed(current, table, 0), sizeof(current));
  while ( at + 1 < table[15] )
  {
    memcpy(next, next_chunk_iterator_packed(next, current), sizeof(next));
    if ( chunk_entry_first_packed(next) - chunk_entry_first_packed(current) == 1 << shift && chunk_entry_second_packed(next) == chunk_entry_second_packed(current)
         && left > 2 )
      --left;
    memcpy(current, next, sizeof(current)), at = next[0];
  }
  (void)low_high;
  if ( calls[1].a != left )
    return 0;
  kind = inv_power_of_two(&low, &high);   /* (power_of_two's state holds the count: its exponent is the one used) */
  if ( kind == 1 ? !((int)left >= low && (int)left <= high) : !(left < 1 || left > 0x40000000u) )
    return 0;
  first_want = calls[0].c + row[6] * (unsigned int)power_exponent_packed;
  if ( !first_want )
    first_want = row[20];
  return second_sum == calls[0].d + row[17] + row[5] * (3 * left >> 1) && first_sum == first_want;
}

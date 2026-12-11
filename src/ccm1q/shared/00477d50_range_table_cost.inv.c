/* Inverse of range_table_cost (00477d50), from its code: both sums cleared; a table without
   entries (+0x3c) leaves them 0; else the spans (+0x38 - +0x34, +0x44 - +0x40),
   choose_offset_shift of the operand (fixed, the second pair when the second span is the
   smaller) adding its costs and giving its row and shift; the smaller span shifted plus one
   at 0x4000 or more makes both sums -1, else the first sum the row's +0x30 and the second
   +0x2c and that count times +0x34 (the value that last increment).  So the sums before are
   lost (any); the trace (the chooser's pre-order record) and the table give the sums after
   (inv_range_table_cost_holds: 1, or 0; the value of the -1 and empty cases is the
   pointer's, not checked). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_range_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum, unsigned int value,
                               const InvDriverCall *calls, int count)
{
  unsigned int first_span = table[14] - table[13], second_span = table[17] - table[16], smaller, entries;
  const unsigned int *row;
  int shift;
  if ( !table[15] )
    return count == 0 && !first_sum && !second_sum;
  if ( count != 1 || calls[0].kind != INV_DRIVER_CHOOSE_OFFSET || calls[0].a != (unsigned int)operand || calls[0].e != (unsigned int)(second_span < first_span) + 2 )
    return 0;
  row = (const unsigned int *)calls[0].b, shift = (int)calls[0].value;
  first_span >>= shift, second_span >>= shift;
  smaller = second_span >= first_span ? first_span : second_span;
  entries = smaller + 1;
  if ( entries >= 0x4000 )
    return first_sum == 0xffffffffu && second_sum == 0xffffffffu;
  return first_sum == calls[0].c + row[12] && second_sum == calls[0].d + row[11] + entries * row[13] && value == row[11] + entries * row[13];
}

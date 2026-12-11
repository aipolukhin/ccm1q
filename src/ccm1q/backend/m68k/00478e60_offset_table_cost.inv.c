/* Inverse of offset_table_cost (00478e60), from its code: both sums cleared; a table without
   entries (+0x3c) leaves them 0; else choose_offset_shift of the operand (free, the second
   pair when the second span is the smaller) adding its costs; the entry size 1, 2 or 4 by
   the chooser's out[3] fitting 8 or 16 bits unsigned (fits_unsigned), its cost row; 0x4000
   entries or more, or the row's +0x60 at 255, make both sums -1; else the first sum the
   row's +0x58 and half the entries times +0x60, the second +0x54, the entries times +0x64
   and the size times (the entries, one more for a byte size with function_alignment other
   than 1) over function_alignment (the value that last increment).  So the sums before are
   lost (any); the trace (the chooser's pre-order record) and the table give the sums after
   (inv_offset_table_cost_holds: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char shift_cost_rows_offset_table[] __asm__("DAT_004a48e0");
extern int function_alignment_offset_table __asm__("DAT_004bc7d0");
int inv_offset_table_cost_holds(const unsigned int *table, const unsigned char *operand, const unsigned int *out, unsigned int first_sum, unsigned int second_sum,
                                unsigned int value, const InvDriverCall *calls, int count)
{
  unsigned int first_span = table[14] - table[13], second_span = table[17] - table[16], entries = table[15], last;
  const unsigned int *row;
  int size, extra;
  if ( !entries )
    return count == 0 && !first_sum && !second_sum;
  if ( count != 1 || calls[0].kind != INV_DRIVER_CHOOSE_OFFSET || calls[0].a != (unsigned int)operand || calls[0].e != (unsigned int)(second_span < first_span) )
    return 0;
  size = !(out[3] & ~inv_fits_unsigned(8)) ? 1 : !(out[3] & ~inv_fits_unsigned(16)) ? 2 : 4;
  row = (const unsigned int *)(shift_cost_rows_offset_table + 108 * (size / 2));
  if ( entries >= 0x4000 || row[24] == 255 )
    return first_sum == 0xffffffffu && second_sum == 0xffffffffu;
  extra = size == 1 && function_alignment_offset_table != 1;
  last = row[21] + entries * row[25] + (unsigned int)size * (entries + (unsigned int)extra) / (unsigned int)function_alignment_offset_table;
  return first_sum == calls[0].c + row[22] + (entries >> 1) * row[24] && second_sum == calls[0].d + last && value == last;
}

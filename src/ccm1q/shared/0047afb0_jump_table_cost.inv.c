/* Inverse of jump_table_cost (0047afb0), from its code: both sums cleared, choose_narrow_shift
   of the operand (its first record) adding its costs and giving its row; then the second sum
   the row's +0x24 and the table's count (+0x14) times the row's +0x14, the first the count
   times +0x18 halved; the value that half.  So the sums before are lost (any); the trace
   (the chooser's pre-order record: its row and the sums it added) and the table give the
   sums after (inv_jump_table_cost_holds: 1 when they and the value are those, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_jump_table_cost_holds(const unsigned int *table, const unsigned char *operand, unsigned int first_sum, unsigned int second_sum, unsigned int value,
                              const InvDriverCall *calls, int count)
{
  const unsigned int *row;
  unsigned int half;
  if ( count != 1 || calls[0].kind != INV_DRIVER_CHOOSE_NARROW || calls[0].a != (unsigned int)operand || (calls[0].e & 1) )
    return 0;
  row = (const unsigned int *)calls[0].b;
  half = table[5] * row[6] >> 1;
  return second_sum == calls[0].d + row[9] + table[5] * row[5] && first_sum == calls[0].c + half && value == half;
}

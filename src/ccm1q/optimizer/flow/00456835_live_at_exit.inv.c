/* Inverse of live_at_exit (00456835), from its code: the record's first live use
   (first_live_use; none: the template error); its owner's membership (+0x10, its +0x20)
   -1: 1; else whether the bit is live at a successor (successor_has_bit) of the loop
   DAT_004b86a8: its +0xc block when its +0x18 byte has flag 2, then each exit of its
   chunks (+0x10, by word 0: a count +4, blocks from +8, their flags bytes from +0x68)
   with flag 2, till one is.  The state is not changed.  So the value is read by the same
   rule (the uses by inv_first_live_use_holds, the bits by inv_successor_has_bit_holds):
   1 when it is the value, 0 not, -1 for no live use (no value: the error). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *loop_live_at_exit __asm__("DAT_004b86a8");

static int live_at(const unsigned int *block, unsigned int bit)
{
  return inv_successor_has_bit_holds(block, bit, 1) == 1;
}

int inv_live_at_exit_holds(const unsigned int *record, int value)
{
  const unsigned int *use, *chunk, *loop = loop_live_at_exit;
  unsigned int bit;
  int live = 0, j;
  if ( !record[1] && ((const unsigned char *)record[3])[36] == 7 )
    return -1;
  for ( use = (const unsigned int *)record[7]; use && (use[3] || !use[4] || !((const unsigned char *)use)[33]); use = (const unsigned int *)use[0] )
    ;
  if ( !use || inv_first_live_use_holds(record, use) != 1 )
    return -1;
  if ( (bit = ((const unsigned int *)use[4])[8]) == 0xffffffffu )
    return value == 1;
  if ( ((const unsigned char *)loop)[24] & 2 )
    live = live_at((const unsigned int *)loop[3], bit);
  for ( chunk = (const unsigned int *)loop[4]; !live && chunk; chunk = (const unsigned int *)chunk[0] )
    for ( j = 0; j < (int)chunk[1]; ++j )
      if ( ((const unsigned char *)chunk)[104 + j] & 2 )
        live |= live_at((const unsigned int *)chunk[2 + j], bit);
  return value == live;
}

/* Inverse of successor_has_bit (0045694e), from its code: by the block's end kind, whether
   a successor (the fall-through for 1, the target for 2/4/6/7, either for 3, the target or a
   case for 5) not on the current record's list (DAT_004b86a8, list_contains) has the bit
   in its bitmap (+0x74, bv_test).  So the value is read by the same rule
   (inv_successor_has_bit_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_record_successor __asm__("DAT_004b86a8");

static int has(const unsigned int *successor, unsigned int bit)
{
  return inv_list_contains_holds(current_record_successor, successor, 1) != 1 && inv_bv_test_holds((const unsigned int *)successor[29], bit, 1) == 1;
}

int inv_successor_has_bit_holds(const unsigned int *block, unsigned int bit, int value)
{
  const unsigned int *chunk;
  int in = 0, j;
  switch ( ((const unsigned char *)block)[36] )
  {
    case 1: in = has((const unsigned int *)block[0], bit); break;
    case 2: case 4: case 6: case 7: in = has((const unsigned int *)block[10], bit); break;
    case 3: in = has((const unsigned int *)block[10], bit) || has((const unsigned int *)block[0], bit); break;
    case 5:
      in = has((const unsigned int *)block[10], bit);
      for ( chunk = *(const unsigned int *const *)((const unsigned char *)block[13] + 4); !in && chunk; chunk = (const unsigned int *)chunk[0] )
        for ( j = 0; !in && j < (int)chunk[1]; ++j )
          in = has((const unsigned int *)chunk[2 * j + 3], bit);
      break;
  }
  return in == (value != 0);
}

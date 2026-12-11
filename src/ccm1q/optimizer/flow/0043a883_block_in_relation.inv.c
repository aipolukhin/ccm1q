/* Inverse of block_in_relation (0043a883), from its code: bv_test of the second block's
   relation mask (+0x5c) at the first block's relation index (+0x3c).  So the value is
   read by inv_bv_test_holds on them. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_block_in_relation_holds(const unsigned int *first, const unsigned int *second, int value)
{
  return inv_bv_test_holds((const unsigned int *)second[23], first[15], value);
}

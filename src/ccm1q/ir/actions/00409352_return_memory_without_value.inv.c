/* Inverse of return_memory_without_value (00409352), from its code: the block's end kind
   (+0x24) set to 6 and its flag 8 (+4) set; the value the block.  So the block before had
   any end kind and its flags but 8 as now (8 itself lost); now its end kind 6 and flag 8,
   the value the block (inv_return_memory_without_value_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_return_memory_without_value_holds(const unsigned char *return_block, const unsigned char *value)
{
  return value == return_block && return_block[0x24] == 6 && (*(const unsigned int *)(return_block + 4) & 8);
}

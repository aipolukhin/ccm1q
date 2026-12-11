/* Inverse of add_predecessors (00407b19), from its code: a block's predecessor count (+8)
   raised by the number, the value it.  So the count before is the value less the number;
   1 when the count is the value. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_add_predecessors(const unsigned int *block, int number, int value, int *count_before)
{
  *count_before = value - number;
  return (int)block[2] == value;
}

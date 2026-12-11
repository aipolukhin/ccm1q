/* Inverse of advance_counter (0047b2c6), from its code: scope_stack_top (DAT_004bcc24)
   advanced by 4.  So the word before is the word now less 4 (modulo 2^32). */
#include "ccm1q_raw.h"
#include "inverse.h"
unsigned int inv_advance_counter_before(unsigned int now)
{
  return now - 4u;
}

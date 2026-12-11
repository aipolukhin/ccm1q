/* Inverse of scratch_substitute (0046800a), from its code: -1 when the mask covers every
   scratch register (DAT_004bc780) or the register is a scratch one; else by the
   register's bank (0..7 data, 8..15 address, 16..23 the third) the bank's first two:
   the second when the mask misses the bank's second's register mask (+4 in
   register_masks), the first when it misses the bank's first's, else -1; another register
   -1.  The state is not changed, so the value is read by the same rule
   (inv_scratch_substitute_holds: 1 when it is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned int scratch_registers_substitute __asm__("DAT_004bc780");
extern unsigned int register_masks_substitute[24] __asm__("DAT_004bc490");
static int rule(int reg, unsigned int mask)
{
  int first;
  if ( !(~mask & scratch_registers_substitute) || reg < 0 || reg > 23 || (register_masks_substitute[reg] & scratch_registers_substitute) )
    return -1;
  first = reg & ~7;
  if ( !(register_masks_substitute[first + 1] & mask) )
    return first + 1;
  if ( !(register_masks_substitute[first] & mask) )
    return first;
  return -1;
}
int inv_scratch_substitute_holds(int reg, unsigned int mask, int value)
{
  return value == rule(reg, mask);
}

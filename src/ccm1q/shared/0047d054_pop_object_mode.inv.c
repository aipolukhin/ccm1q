/* Inverse of pop_object_mode (0047d054), from its code: a depth above 0 one less and the
   mode the stack's entry there (0 at 64 deep or more); a depth not above 0 nothing.  So
   from the state now the ways: 1 popped (the depth before one more; the mode now that
   entry; the mode before lost), 2 unchanged (the depth now not above 0)
   (inv_pop_object_mode: the ways). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char object_mode_pop __asm__("DAT_004b9cc4");
extern signed char object_mode_stack_pop[64] __asm__("DAT_004b9920");
extern int object_mode_depth_pop __asm__("DAT_004b9960");
int inv_pop_object_mode(void)
{
  int depth = object_mode_depth_pop, ways = 0;
  if ( depth >= 0 && object_mode_pop == (depth >= 64 ? 0 : object_mode_stack_pop[depth]) )
    ways |= 1;
  if ( depth <= 0 )
    ways |= 2;
  return ways;
}

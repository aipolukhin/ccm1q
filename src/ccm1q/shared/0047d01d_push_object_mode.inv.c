/* Inverse of push_object_mode (0047d01d), from its code: the object mode DAT_004b9cc4 saved
   on the stack DAT_004b9920 at the depth DAT_004b9960 when below 64, the depth one more,
   the mode the byte given; the value it.  So the depth before is one less; the mode before
   the stack's entry there (below 64; else lost); now the mode the value's byte
   (inv_push_object_mode: 1 when the mode now is the value, the mode before in *before and
   *known (0: lost); 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char object_mode_push __asm__("DAT_004b9cc4");
extern signed char object_mode_stack_push[64] __asm__("DAT_004b9920");
extern int object_mode_depth_push __asm__("DAT_004b9960");
int inv_push_object_mode(signed char value, signed char *before, int *known)
{
  int depth = object_mode_depth_push - 1;
  if ( object_mode_push != value )
    return 0;
  *known = depth >= 0 && depth < 64;
  *before = *known ? object_mode_stack_push[depth] : 0;
  return 1;
}

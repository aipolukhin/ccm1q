/* 0047d054 pop_object_mode (READ: the object mode popped from its stack (0 past 64 deep; none when empty)) */
#include "ccm1q_raw.h"
extern char object_mode __asm__("DAT_004b9cc4");
extern char object_mode_stack[64] __asm__("DAT_004b9920");
extern int object_mode_depth __asm__("DAT_004b9960");
void pop_object_mode() __asm__("FUN_0047d054");

void pop_object_mode()
{
  if ( object_mode_depth > 0 )
  {
    if ( --object_mode_depth >= 64 )
      object_mode = 0;
    else
      object_mode = object_mode_stack[object_mode_depth];
  }
}

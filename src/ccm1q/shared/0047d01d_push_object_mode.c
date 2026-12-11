/* 0047d01d push_object_mode (READ: the object mode DAT_004b9cc4 pushed on its 64-deep stack DAT_004b9920 (depth DAT_004b9960, counted past 64) and set to the given) */
#include "ccm1q_raw.h"
extern char object_mode_stack[64] __asm__("DAT_004b9920");
extern int object_mode_depth __asm__("DAT_004b9960");
extern char object_mode __asm__("DAT_004b9cc4");
char __cdecl push_object_mode(char new_mode) __asm__("FUN_0047d01d");

char __cdecl push_object_mode(char new_mode)
{
  if ( object_mode_depth < 64 )
    object_mode_stack[object_mode_depth] = object_mode;
  ++object_mode_depth;
  object_mode = new_mode;
  return new_mode;
}

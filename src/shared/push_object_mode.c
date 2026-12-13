#include "compiler_abi.h"
extern char object_mode_stack[64];
extern int object_mode_depth;
extern char object_mode;
char __cdecl push_object_mode(char new_mode);

char __cdecl push_object_mode(char new_mode)
{
  if ( object_mode_depth < 64 )
    object_mode_stack[object_mode_depth] = object_mode;
  ++object_mode_depth;
  object_mode = new_mode;
  return new_mode;
}

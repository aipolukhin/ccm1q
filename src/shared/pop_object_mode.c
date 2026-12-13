#include "compiler_abi.h"
extern char object_mode;
extern char object_mode_stack[64];
extern int object_mode_depth;
void pop_object_mode();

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

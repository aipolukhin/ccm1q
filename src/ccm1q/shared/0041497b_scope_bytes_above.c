/* 0041497b scope_bytes_above (READ: the frame bytes of the scopes nested deeper than a depth (DAT_004be7f0 by DAT_004be870)) */
#include "ccm1q_raw.h"
extern int block_nesting_depth __asm__("DAT_004be870");
extern __int16 scope_frame_bytes[64] __asm__("DAT_004be7f0");
int __cdecl scope_bytes_above(int scope_depth) __asm__("FUN_0041497b");

int __cdecl scope_bytes_above(int scope_depth)
{
  int frame_bytes; // [esp+Ch] [ebp-4h]

  frame_bytes = 0;
  if ( block_nesting_depth <= scope_depth )
    return 0;
  do
    frame_bytes += (unsigned __int16)scope_frame_bytes[++scope_depth];
  while ( block_nesting_depth != scope_depth );
  return frame_bytes;
}

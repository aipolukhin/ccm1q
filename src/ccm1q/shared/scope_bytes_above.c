#include "compiler_abi.h"
extern int block_nesting_depth;
extern short scope_frame_bytes[64];
int __cdecl scope_bytes_above(int scope_depth);

int __cdecl scope_bytes_above(int scope_depth)
{
  int frame_bytes;

  frame_bytes = 0;
  if ( block_nesting_depth <= scope_depth )
    return 0;
  do
    frame_bytes += (unsigned short)scope_frame_bytes[++scope_depth];
  while ( block_nesting_depth != scope_depth );
  return frame_bytes;
}

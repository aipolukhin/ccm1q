#include "compiler_abi.h"
extern int alignment_floor;
extern int default_alignment_floor;
void __cdecl set_alignment_floor(int requested_alignment);

void __cdecl set_alignment_floor(int requested_alignment)
{
  alignment_floor = default_alignment_floor;
  if ( requested_alignment )
    alignment_floor = requested_alignment;
}

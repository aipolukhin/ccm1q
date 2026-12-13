#include "compiler_abi.h"
extern int alignment_ceiling;
extern int stack_alignment;
void __cdecl set_alignment_ceiling(int requested_alignment);

void __cdecl set_alignment_ceiling(int requested_alignment)
{
  alignment_ceiling = stack_alignment;
  if ( requested_alignment )
    alignment_ceiling = requested_alignment;
}

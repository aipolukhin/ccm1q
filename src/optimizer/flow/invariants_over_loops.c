#include "compiler_abi.h"
extern int __cdecl loop_invariants(int);
void __cdecl invariants_over_loops(int loop_record);

void __cdecl invariants_over_loops(int loop_record)
{
  if ( loop_record )
  {
    invariants_over_loops(*(unsigned int *)(loop_record + 8));
    loop_invariants(loop_record);
    invariants_over_loops(*(unsigned int *)(loop_record + 4));
  }
}

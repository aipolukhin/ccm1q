#include "compiler_abi.h"
extern int loop_invariants(int);
void invariants_over_loops(int loop_record)
{
  if ( loop_record )
  {
    invariants_over_loops(*(unsigned int *)(loop_record + 8));
    loop_invariants(loop_record);
    invariants_over_loops(*(unsigned int *)(loop_record + 4));
  }
}

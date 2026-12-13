#include "compiler_abi.h"
#include "flow_lists.h"

void invariants_over_loops(int loop_record)
{
  if ( loop_record )
  {
    invariants_over_loops(*(unsigned int *)(loop_record + 8));
    loop_invariants((SdsLoopRecord *)loop_record);
    invariants_over_loops(*(unsigned int *)(loop_record + 4));
  }
}

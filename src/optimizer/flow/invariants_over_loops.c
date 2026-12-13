#include "compiler_abi.h"
#include "flow_lists.h"

void invariants_over_loops(SdsLoopRecord *loop)
{
  if ( loop )
  {
    invariants_over_loops(loop->first_child);
    loop_invariants(loop);
    invariants_over_loops(loop->next_sibling);
  }
}

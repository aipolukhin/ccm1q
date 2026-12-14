#include "flow_blocks.h"


void patch_jumps(const SdsStatementJumpList *jumps)
{
  for (const SdsDeferredJump *jump = jumps->pending; jump; jump = jump->next)
    set_jump_target(jump->source, jumps->target);
}

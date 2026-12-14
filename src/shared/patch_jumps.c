#include "flow_blocks.h"

void set_jump_target(int source, int target);

void patch_jumps(const SdsStatementJumpList *jumps)
{
  for (const SdsDeferredJump *jump = jumps->pending; jump; jump = jump->next)
    set_jump_target((int)jump->source, (int)jumps->target);
}

#include "flow_blocks.h"

void restore_jump_list(SdsStatementJumpList *current, const SdsStatementJumpList *saved)
{
  *current = *saved;
}

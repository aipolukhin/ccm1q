#include "flow_blocks.h"

void save_jump_list(SdsStatementJumpList *current, SdsStatementJumpList *saved)
{
  *saved = *current;
  *current = (SdsStatementJumpList){0};
}

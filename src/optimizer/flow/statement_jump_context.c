/* Save and restore jump lists around nested statements. */
#include "flow_blocks.h"

void save_jump_list(SdsStatementJumpList *current, SdsStatementJumpList *saved)
{
  *saved = *current;
  *current = (SdsStatementJumpList){0};
}

void restore_jump_list(SdsStatementJumpList *current, const SdsStatementJumpList *saved)
{
  *current = *saved;
}

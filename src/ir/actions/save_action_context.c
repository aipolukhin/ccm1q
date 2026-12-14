#include "compiler_abi.h"
#include "ir_actions.h"

extern int last_listing_line_number;

int save_action_context(SdsBasicBlock *block, SdsActionContext *context)
{
  context->block = block;
  context->tail = block->last_action;
  context->listing_line = last_listing_line_number;
  return last_listing_line_number;
}

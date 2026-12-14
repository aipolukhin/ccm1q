/* Save and restore action generation state. */
#include "compiler_abi.h"
#include "ir_actions.h"
#include "driver_diagnostics.h"

extern int last_listing_line_number;
extern char str_restore_action_context[];
extern int last_action_kind;

int save_action_context(SdsBasicBlock *block, SdsActionContext *context)
{
  context->block = block;
  context->tail = block->last_action;
  context->listing_line = last_listing_line_number;
  return last_listing_line_number;
}

int restore_action_context(SdsBasicBlock *block, const SdsActionContext *context)
{
  if (context->block != block)
    report_internal_error(str_restore_action_context);

  block->last_action = context->tail;
  if (context->tail) {
    context->tail->next = 0;
    last_action_kind = context->tail->kind;
  } else {
    block->first_action = 0;
    last_action_kind = 0;
  }
  last_listing_line_number = context->listing_line;
  return last_listing_line_number;
}

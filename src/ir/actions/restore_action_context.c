#include "compiler_abi.h"
#include "ir_actions.h"

int ccm_template_error(char *message);
extern char str_restore_action_context[];
extern int last_action_kind;
extern int last_listing_line_number;

int restore_action_context(SdsBasicBlock *block, const SdsActionContext *context)
{
  if (context->block != block)
    ccm_template_error(str_restore_action_context);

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

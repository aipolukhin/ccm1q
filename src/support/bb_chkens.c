#include "compiler_abi.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

void bb_clnens(SdsAction *actions);
int push_diagnostic_position(int position);
int set_diagnostic_position(int position);
int pop_diagnostic_position(void);
extern char unknown_exit_before[];
extern char unknown_action[];
extern char unknown_exit_after[];
int bb_chkens(SdsSourceFlowBlock *first_block)
{
  for (SdsSourceFlowBlock *block = first_block; block; block = block->next)
  {
    bb_clnens(block->first_action);
    switch (block->branch_kind)
    {
      case SDS_BRANCH_NONE:
      case SDS_BRANCH_FALL_THROUGH:
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_MEMORY:
        break;
      case SDS_BRANCH_CONDITIONAL:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_SWITCH:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        reset_expression_rewrite_state(block->branch_expression);
        break;
      default:
        report_internal_error(unknown_exit_before);
        break;
    }
  }

  push_diagnostic_position(0);
  for (SdsSourceFlowBlock *block = first_block; block; block = block->next)
  {
    for (SdsAction *action = block->first_action; action; action = action->next)
    {
      unsigned int kind = action->kind;
      if (kind == SDS_ACTION_SOURCE_LABEL)
      {
        const SdsSymbol *label = action->source_label;
        if (label->record_class >= SDS_SYMBOL_FIRST_STATEMENT_RECORD &&
            label->record_class <= SDS_SYMBOL_LAST_STATEMENT_RECORD)
          set_diagnostic_position(label->label_source_position);
      }
      else if (kind < SDS_ACTION_EXPRESSION || kind == 22 || kind > SDS_ACTION_FUNCTION_ENTRY)
        report_internal_error(unknown_action);
    }
    switch (block->branch_kind)
    {
      case SDS_BRANCH_NONE:
      case SDS_BRANCH_FALL_THROUGH:
      case SDS_BRANCH_JUMP:
      case SDS_BRANCH_RETURN_MEMORY:
        break;
      case SDS_BRANCH_CONDITIONAL:
      case SDS_BRANCH_RETURN_VALUE:
      case SDS_BRANCH_SWITCH:
      case SDS_BRANCH_JUMP_WITH_CONDITION:
        break;
      default:
        report_internal_error(unknown_exit_after);
        break;
    }
  }
  return pop_diagnostic_position();
}

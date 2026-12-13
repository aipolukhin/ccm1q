#include "compiler_abi.h"
#include "ir_action_codes.h"

typedef struct {
  SdsBasicBlock header;
  unsigned int branch_exit_storage;
  SdsExpression *exit_expression;
} BlockExitView;

typedef struct {
  unsigned char prefix[18];
  unsigned short diagnostic_position;
  signed char record_class;
} LabelPositionView;

_Static_assert(__builtin_offsetof(BlockExitView, exit_expression) == 48, "compiler block exit offset");

extern void __cdecl bb_clnens(SdsAction *actions);
extern void __cdecl reset_expression_rewrite_state(int expression);
extern char __cdecl ccm_template_error(char *message);
extern int __cdecl push_diagnostic_position(int position);
extern int __cdecl set_diagnostic_position(int position);
extern int __cdecl pop_diagnostic_position(void);
extern unsigned int __cdecl return_third(unsigned int block, unsigned int action, unsigned int expression);
extern char unknown_exit_before[];
extern char unknown_action[];
extern char unknown_exit_after[];
int __cdecl bb_chkens(SdsBasicBlock *first_block);

int __cdecl bb_chkens(SdsBasicBlock *first_block)
{
  for (SdsBasicBlock *block = first_block; block; block = block->next)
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
        reset_expression_rewrite_state((int)((BlockExitView *)block)->exit_expression);
        break;
      default:
        ccm_template_error(unknown_exit_before);
        break;
    }
  }

  push_diagnostic_position(0);
  for (SdsBasicBlock *block = first_block; block; block = block->next)
  {
    for (SdsAction *action = block->first_action; action; action = action->next)
    {
      unsigned int kind = action->kind;
      if (kind >= 1 && kind <= 3)
        action->payload = return_third((unsigned int)block, (unsigned int)action, action->payload);
      else if (kind == 5)
      {
        const LabelPositionView *label = (const LabelPositionView *)action->payload;
        if (label->record_class >= 32 && label->record_class <= 79)
          set_diagnostic_position(label->diagnostic_position);
      }
      else if (kind < 4 || kind == 22 || kind > 30)
        ccm_template_error(unknown_action);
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
      {
        BlockExitView *view = (BlockExitView *)block;
        view->exit_expression = (SdsExpression *)return_third((unsigned int)block, 0, (unsigned int)view->exit_expression);
        break;
      }
      default:
        ccm_template_error(unknown_exit_after);
        break;
    }
  }
  return pop_diagnostic_position();
}

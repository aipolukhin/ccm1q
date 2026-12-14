#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "expression_operands.h"
#include "driver_diagnostics.h"

extern char unknown_cleanup_action_message[];
void bb_clnens(SdsAction *first_action)
{
  for (SdsAction *action = first_action; action; action = action->next)
  {
    unsigned int kind = action->kind;
    if (kind >= SDS_ACTION_EXPRESSION && kind <= SDS_ACTION_ASSIGN_PARAMETER)
      reset_expression_rewrite_state(action->expression);
    else if (kind < 4 || kind == 22 || kind > 30)
      report_internal_error(unknown_cleanup_action_message);
  }
}

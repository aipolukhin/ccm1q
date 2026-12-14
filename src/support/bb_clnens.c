#include "compiler_abi.h"
#include "driver_diagnostics.h"

void reset_expression_rewrite_state(int expression);
extern char unknown_cleanup_action_message[];
void bb_clnens(SdsAction *first_action)
{
  for (SdsAction *action = first_action; action; action = action->next)
  {
    unsigned int kind = action->kind;
    if (kind >= 1 && kind <= 3)
      reset_expression_rewrite_state(action->payload);
    else if (kind < 4 || kind == 22 || kind > 30)
      report_internal_error(unknown_cleanup_action_message);
  }
}

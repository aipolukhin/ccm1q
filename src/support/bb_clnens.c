#include "compiler_abi.h"

extern void __cdecl reset_expression_rewrite_state(int expression);
extern char __cdecl ccm_template_error(char *message);
extern char unknown_action[];
void __cdecl bb_clnens(SdsAction *first_action);

void __cdecl bb_clnens(SdsAction *first_action)
{
  for (SdsAction *action = first_action; action; action = action->next)
  {
    unsigned int kind = action->kind;
    if (kind >= 1 && kind <= 3)
      reset_expression_rewrite_state(action->payload);
    else if (kind < 4 || kind == 22 || kind > 30)
      ccm_template_error(unknown_action);
  }
}

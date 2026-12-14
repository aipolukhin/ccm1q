#include "compiler_abi.h"
#include "fold_analysis.h"
#include "ir_action_codes.h"

int has_temporary_binding_between(const SdsSourceStatement *first,
                                  const SdsSourceStatement *last)
{
  const SdsAction *definition = first->action_or_context;
  const SdsAction *end = last->action_or_context;

  for (const SdsAction *action = definition->next; action != end; action = action->next) {
    if (action->kind == SDS_ACTION_BIND_TEMPORARY)
      return 1;
  }
  return 0;
}

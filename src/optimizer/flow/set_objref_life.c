#include "compiler_abi.h"
#include "driver_diagnostics.h"

SdsSourceRewriteUse *find_rewrite_use(void *context_handle, void *owner_identity, int create_if_missing);
extern char str_set_objref_life[];
SdsSourceBinding *set_objref_life(void *context, void *owner_identity, SdsSourceBinding *selected_binding);

SdsSourceBinding *set_objref_life(
        void *context,
        void *owner_identity,
        SdsSourceBinding *selected_binding)
{
  SdsSourceBinding *result;
  SdsSourceBinding *use_binding;

  result = (SdsSourceBinding *)find_rewrite_use(context, owner_identity, 0);
  use_binding = result;
  if ( result )
  {
    if ( result->previous_in_cost_order )
    {
      if ( result->previous_in_cost_order != selected_binding )
        report_internal_error(str_set_objref_life);
    }
    use_binding->previous_in_cost_order = selected_binding;
    return selected_binding;
  }
  return result;
}

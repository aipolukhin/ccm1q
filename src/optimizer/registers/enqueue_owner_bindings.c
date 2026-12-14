#include "compiler_abi.h"
#include "cost_order.h"
#include "symbol_kinds.h"

extern SdsSourceScopeOwner *scope_owner_list;

static void enqueue_cost_bindings(SdsSourceBinding *bindings)
{
  for ( SdsSourceBinding *binding = bindings; binding; binding = binding->next_in_owner_list_candidate )
  {
    if ( !binding->redirect_binding )
      ccm1q_cost_prepend(binding, 0);
  }
}

void enqueue_owner_bindings(void)
{
  for ( SdsSourceScopeOwner *owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list )
  {
    SdsSourceVariableAnalysis *source = owner->source_analysis_or_payload;
    if ( owner->membership_index == (unsigned int)-1 && !(owner->owner_flags & (SDS_OWNER_VARIANT | SDS_OWNER_AUTO_ADDRESS)) )
    {
      if ( source && (source->flags & (SDS_SYMBOL_LOCAL_OBJECT | SDS_SYMBOL_FORMAL_PARAMETER)) )
        source->flags |= SDS_SYMBOL_FREQUENCY_CANDIDATE;
    }
    else if ( owner->second_binding || owner->first_binding )
    {
      source->flags |= SDS_SYMBOL_FREQUENCY_CANDIDATE;
    }
    enqueue_cost_bindings(owner->second_binding);
    enqueue_cost_bindings(owner->first_binding);
  }
}

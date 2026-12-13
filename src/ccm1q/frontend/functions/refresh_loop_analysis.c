#include "compiler_abi.h"
#include "options_file.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern SdsSourceBinding *__cdecl binding_at_or_new(SdsSourceScopeOwner *owner, unsigned int raw_context, int list_selector);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern SdsSourceFlowBlock *__cdecl order_dominator_tree(int);
extern SdsSourceFlowBlock *__cdecl find_loops(SdsSourceFlowBlock *);
extern int __cdecl dump_variant_lifetimes(const SdsSourceFlowBlock *);
extern int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlock *);
int __cdecl refresh_loop_analysis(void *source_context);

int __cdecl refresh_loop_analysis(void *source_context)
{
  SdsSourceBinding *exit_binding;
  int result;
  struct SdsSourceBinding *variant_binding;
  SdsBitmapChunk *body_lifetime;
  unsigned int context_count;
  SdsBitmapChunk *lifetime;
  SdsSourceBitmapPayload *source_analysis_or_payload;
  SdsSourceScopeOwner *owner;
  SdsSourceScopeOwner *owner_to_rebind;
  SdsSourceScopeOwner *owner_with_variant;
  SdsBitmapChunk *full_lifetime;
  SdsSourceBinding *body_binding;
  SdsSourceBinding *cost_binding;

  full_lifetime = bv_new(statement_count, 1);
  for ( owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list )
  {
    owner->first_binding = 0;
    owner->second_binding = 0;
  }
  for ( owner_to_rebind = scope_owner_list; owner_to_rebind; owner_to_rebind = owner_to_rebind->next_in_source_owner_list )
  {
    if ( (owner_to_rebind->binding_success_flags & 4) != 0 )
    {
      source_analysis_or_payload = (SdsSourceBitmapPayload *)owner_to_rebind->source_analysis_or_payload;
      lifetime = source_analysis_or_payload->lifetime_descriptor->bitmap;
      context_count = source_analysis_or_payload->lifetime_descriptor->context_count;
      if ( (source_analysis_or_payload->source_flags_low & 2) != 0 )
      {
        exit_binding = binding_at_or_new(owner_to_rebind, 0xFFFFFFFF, 1);
        exit_binding->statement_index_bitmap = lifetime;
        exit_binding->unsigned_cost_tie = context_count;
      }
      body_lifetime = bv_new(statement_count, 0);
      bv_cpy(body_lifetime, lifetime);
      bv_set(body_lifetime, statement_count - 1, 0);
      body_binding = binding_at_or_new(owner_to_rebind, 0xFFFFFFFF, 0);
      body_binding->statement_index_bitmap = body_lifetime;
      body_binding->unsigned_cost_tie = context_count - bv_test(lifetime, statement_count - 1);
      owner_to_rebind->location_event_index = 0;
    }
    else
    {
      for ( cost_binding = binding_at_or_new(owner_to_rebind, 0xFFFFFFFF, 0); cost_binding; cost_binding = cost_binding->cost_parent_chain )
      {
        cost_binding->statement_index_bitmap = full_lifetime;
        cost_binding->unsigned_cost_tie = statement_count;
        cost_binding->scope_or_alias_owner_candidate->location_event_index = 0;
      }
    }
  }
  for ( owner_with_variant = scope_owner_list; owner_with_variant; owner_with_variant = owner_with_variant->next_in_source_owner_list )
  {
    for ( variant_binding = owner_with_variant->second_binding; variant_binding; variant_binding = variant_binding->next_in_owner_list_candidate )
    {
      if ( variant_binding->cost_kind == 19 )
      {
        variant_binding->statement_index_bitmap = full_lifetime;
        variant_binding->unsigned_cost_tie = statement_count;
        variant_binding->scope_or_alias_owner_candidate->location_event_index = 0;
      }
    }
  }
  order_dominator_tree(0);
  find_loops(0);
  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
  {
    dump_variant_lifetimes((const SdsSourceFlowBlock *)source_context);
    return dump_invariant_lifetimes((const SdsSourceFlowBlock *)source_context);
  }
  return result;
}

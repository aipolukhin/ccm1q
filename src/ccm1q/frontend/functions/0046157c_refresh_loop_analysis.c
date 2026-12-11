/* 0046157c refresh_loop_analysis (READ: bit vectors again, dominator order 0043a43f, find_loops 00453610, 00473da9/0047405b dumps) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern SdsSourceBindingCandidate *__cdecl binding_at_or_new(SdsSourceScopeOwnerCandidate *owner, unsigned int raw_context, int list_selector) __asm__("FUN_004048a6");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern BOOL __cdecl bv_test(_DWORD *, unsigned int) __asm__("FUN_00410c9c");
extern SdsSourceFlowBlockCandidate *__cdecl order_dominator_tree(int) __asm__("FUN_0043a43f");
extern SdsSourceFlowBlockCandidate *__cdecl find_loops(SdsSourceFlowBlockCandidate *) __asm__("FUN_00453610");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl dump_variant_lifetimes(const SdsSourceFlowBlockCandidate *) __asm__("FUN_00473da9");
extern int __cdecl dump_invariant_lifetimes(const SdsSourceFlowBlockCandidate *) __asm__("FUN_0047405b");
int __cdecl refresh_loop_analysis(void *source_context) __asm__("FUN_0046157c");

int __cdecl refresh_loop_analysis(void *source_context)
{
  SdsSourceBindingCandidate *exit_binding; // eax
  int result; // eax
  struct SdsSourceBindingCandidate *variant_binding; // [esp+Ch] [ebp-28h]
  SdsBitmapChunkCandidate *body_lifetime; // [esp+10h] [ebp-24h]
  unsigned int context_count_14; // [esp+14h] [ebp-20h]
  SdsBitmapChunkCandidate *lifetime; // [esp+18h] [ebp-1Ch]
  SdsSourceBitmapPayloadCandidate *source_analysis_or_payload_24; // [esp+1Ch] [ebp-18h]
  SdsSourceScopeOwnerCandidate *owner; // [esp+28h] [ebp-Ch]
  SdsSourceScopeOwnerCandidate *owner_to_rebind; // [esp+28h] [ebp-Ch]
  SdsSourceScopeOwnerCandidate *owner_with_variant; // [esp+28h] [ebp-Ch]
  SdsBitmapChunkCandidate *full_lifetime; // [esp+2Ch] [ebp-8h]
  SdsSourceBindingCandidate *body_binding; // [esp+30h] [ebp-4h]
  SdsSourceBindingCandidate *cost_binding; // [esp+30h] [ebp-4h]

  full_lifetime = bv_new(statement_count, 1);
  for ( owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list_00 )
  {
    owner->first_binding_58 = nullptr;
    owner->second_binding_5c = nullptr;
  }
  for ( owner_to_rebind = scope_owner_list; owner_to_rebind; owner_to_rebind = owner_to_rebind->next_in_source_owner_list_00 )
  {
    if ( (owner_to_rebind->binding_success_flags_14 & 4) != 0 )
    {
      source_analysis_or_payload_24 = (SdsSourceBitmapPayloadCandidate *)owner_to_rebind->source_analysis_or_payload_24;
      lifetime = source_analysis_or_payload_24->descriptor_2c->bitmap_10;
      context_count_14 = source_analysis_or_payload_24->descriptor_2c->context_count_14;
      if ( (source_analysis_or_payload_24->flags_08 & 2) != 0 )
      {
        exit_binding = binding_at_or_new(owner_to_rebind, 0xFFFFFFFF, 1);
        exit_binding->statement_index_bitmap_2c = lifetime;
        exit_binding->unsigned_cost_tie_28 = context_count_14;
      }
      body_lifetime = bv_new(statement_count, 0);
      bv_cpy(body_lifetime, lifetime);
      bv_set(body_lifetime, statement_count - 1, 0);
      body_binding = binding_at_or_new(owner_to_rebind, 0xFFFFFFFF, 0);
      body_binding->statement_index_bitmap_2c = body_lifetime;
      body_binding->unsigned_cost_tie_28 = context_count_14 - bv_test(lifetime, statement_count - 1);
      owner_to_rebind->location_event_index_18 = 0;
    }
    else
    {
      for ( cost_binding = binding_at_or_new(owner_to_rebind, 0xFFFFFFFF, 0); cost_binding; cost_binding = cost_binding->cost_parent_chain_34 )
      {
        cost_binding->statement_index_bitmap_2c = full_lifetime;
        cost_binding->unsigned_cost_tie_28 = statement_count;
        cost_binding->scope_or_alias_owner_candidate->location_event_index_18 = 0;
      }
    }
  }
  for ( owner_with_variant = scope_owner_list; owner_with_variant; owner_with_variant = owner_with_variant->next_in_source_owner_list_00 )
  {
    for ( variant_binding = owner_with_variant->second_binding_5c; variant_binding; variant_binding = variant_binding->next_in_owner_list_candidate )
    {
      if ( variant_binding->cost_kind_31 == 19 )
      {
        variant_binding->statement_index_bitmap_2c = full_lifetime;
        variant_binding->unsigned_cost_tie_28 = statement_count;
        variant_binding->scope_or_alias_owner_candidate->location_event_index_18 = 0;
      }
    }
  }
  order_dominator_tree(0);
  find_loops(nullptr);
  result = opt_5b_function_dump;
  if ( opt_5b_function_dump )
  {
    dump_variant_lifetimes((const SdsSourceFlowBlockCandidate *)source_context);
    return dump_invariant_lifetimes((const SdsSourceFlowBlockCandidate *)source_context);
  }
  return result;
}

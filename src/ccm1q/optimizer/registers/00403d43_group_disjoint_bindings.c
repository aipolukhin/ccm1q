/* 00403d43 group_disjoint_bindings (READ: bindings with surplus > 0, the same grouping key and disjoint statement bitmaps join a new group binding) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int statement_count __asm__("DAT_004bd648");
extern SdsSourceBindingCandidate *ccm1q_cost_head __asm__("DAT_004b7094");
extern int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");
extern SdsSourceBindingCandidate *__cdecl new_group_binding() __asm__("FUN_00404253");
extern struct SdsSourceBindingCandidate *__cdecl ccm1q_cost_prepend(struct SdsSourceBindingCandidate *, struct SdsSourceBindingCandidate *) __asm__("FUN_00403cbd");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern int __cdecl bv_is_and_null(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_004112bf");
extern SdsSourceBindingCandidate *__cdecl cost_order_raise(SdsSourceBindingCandidate *binding) __asm__("FUN_004042d7");
extern SdsSourceBindingCandidate *__cdecl cost_order_unlink(SdsSourceBindingCandidate **) __asm__("FUN_004041fc");
extern SdsSourceBindingCandidate *__cdecl cost_order_lower(SdsSourceBindingCandidate *binding) __asm__("FUN_0040450b");
SdsSourceBindingCandidate *group_disjoint_bindings() __asm__("FUN_00403d43");

SdsSourceBindingCandidate *group_disjoint_bindings()
{
  SdsSourceBindingCandidate *result; // eax
  SdsSourceScopeOwnerCandidate *alias_owner; // [esp+18h] [ebp-48h]
  SdsSourceBindingCandidate *alias_group; // [esp+1Ch] [ebp-44h]
  struct SdsSourceBindingCandidate *alias_candidate; // [esp+20h] [ebp-40h]
  struct SdsSourceBindingCandidate *alias_last; // [esp+24h] [ebp-3Ch]
  int group_surplus; // [esp+28h] [ebp-38h]
  struct SdsSourceBindingCandidate *member; // [esp+2Ch] [ebp-34h]
  struct SdsSourceBindingCandidate *alias_head; // [esp+2Ch] [ebp-34h]
  struct SdsSourceBindingCandidate *member_slot; // [esp+30h] [ebp-30h]
  SdsBitmapChunkCandidate *union_bitmap; // [esp+40h] [ebp-20h]
  int not_full; // [esp+44h] [ebp-1Ch]
  SdsSourceBindingCandidate *group_last; // [esp+48h] [ebp-18h]
  struct SdsSourceBindingCandidate *candidate; // [esp+4Ch] [ebp-14h]
  SdsSourceBindingCandidate *group; // [esp+50h] [ebp-10h]
  unsigned int grouping_key; // [esp+54h] [ebp-Ch]
  SdsSourceBindingCandidate *binding_scan; // [esp+58h] [ebp-8h]
  SdsSourceBindingCandidate *group_scan; // [esp+58h] [ebp-8h]
  const SdsBitmapChunkCandidate *full_vector; // [esp+5Ch] [ebp-4h]

  full_vector = bv_new(statement_count, 1);
  for ( binding_scan = ccm1q_cost_head; binding_scan && binding_scan->surplus_4c > 0; binding_scan = binding_scan->next_in_cost_order )
  {
    grouping_key = binding_scan->opaque_grouping_key_54;
    if ( grouping_key && (binding_scan->binding_flags & 0x10) == 0 )
    {
      group = nullptr;
      union_bitmap = binding_scan->statement_index_bitmap_2c;
      not_full = bv_cmp(union_bitmap, full_vector);
      for ( candidate = binding_scan->next_in_cost_order; not_full && candidate && candidate->surplus_4c > 0; candidate = candidate->next_in_cost_order )
      {
        if ( candidate->opaque_grouping_key_54 == grouping_key
          && (candidate->binding_flags & 0x10) == 0
          && bv_is_and_null(union_bitmap, candidate->statement_index_bitmap_2c) )
        {
          if ( !group )
          {
            group = new_group_binding();
            ccm1q_cost_prepend(group, binding_scan->previous_in_cost_order);
            group->statement_index_bitmap_2c = bv_new(statement_count, 0);
            bv_cpy(group->statement_index_bitmap_2c, union_bitmap);
            union_bitmap = group->statement_index_bitmap_2c;
            group->opaque_grouping_key_54 = grouping_key;
            group->binding_flags |= 8u;
            group->group_member_chain_08 = binding_scan;
            group_last = binding_scan;
            binding_scan->binding_flags |= 0x10u;
            binding_scan->group_member_chain_08 = nullptr;
            group->weighted_score_48 = binding_scan->weighted_score_48;
            group->surplus_4c = binding_scan->surplus_4c;
            group->unsigned_cost_tie_28 = binding_scan->unsigned_cost_tie_28;
          }
          bv_or(union_bitmap, candidate->statement_index_bitmap_2c);
          not_full = bv_cmp(union_bitmap, full_vector);
          group_last->group_member_chain_08 = candidate;
          group_last = candidate;
          candidate->binding_flags |= 0x10u;
          candidate->group_member_chain_08 = nullptr;
          group->unsigned_cost_tie_28 += candidate->unsigned_cost_tie_28;
          group->weighted_score_48 += candidate->weighted_score_48;
          group->surplus_4c += candidate->surplus_4c;
        }
      }
      if ( group )
        cost_order_raise(group);
    }
  }
  result = ccm1q_cost_head;
  for ( group_scan = ccm1q_cost_head; group_scan; group_scan = group_scan->next_in_cost_order )
  {
    if ( (group_scan->binding_flags & 8) != 0 )
    {
      group_surplus = group_scan->surplus_4c;
      member_slot = group_scan;
      for ( member = group_scan->group_member_chain_08; member; member = member->group_member_chain_08 )
      {
        cost_order_unlink(&member->next_in_cost_order);
        member->surplus_50 = group_surplus;
        ccm1q_cost_prepend(member, member_slot);
        member_slot = member;
      }
      for ( alias_head = group_scan->group_member_chain_08; alias_head; alias_head = alias_head->group_member_chain_08 )
      {
        if ( (alias_head->binding_flags & 0x40) == 0 )
        {
          alias_group = nullptr;
          alias_owner = alias_head->scope_or_alias_owner_candidate;
          for ( alias_candidate = alias_head->group_member_chain_08; alias_candidate; alias_candidate = alias_candidate->group_member_chain_08 )
          {
            if ( (alias_candidate->binding_flags & 0x40) == 0 && alias_candidate->scope_or_alias_owner_candidate == alias_owner )
            {
              if ( !alias_group )
              {
                alias_group = new_group_binding();
                ccm1q_cost_prepend(alias_group, alias_head->previous_in_cost_order);
                alias_group->binding_flags |= 0x20u;
                alias_group->alias_next_candidate = alias_head;
                alias_last = alias_head;
                alias_head->binding_flags |= 0x40u;
                alias_head->alias_next_candidate = nullptr;
                alias_group->surplus_50 = alias_head->surplus_50;
                alias_group->surplus_4c = alias_head->surplus_4c;
                alias_group->weighted_score_48 = alias_head->weighted_score_48;
                alias_group->scope_or_alias_owner_candidate = alias_owner;
                alias_group->cost_kind_31 = alias_head->cost_kind_31;
                alias_group->unsigned_cost_tie_28 = alias_head->unsigned_cost_tie_28;
              }
              alias_last->alias_next_candidate = alias_candidate;
              alias_last = alias_candidate;
              alias_candidate->alias_next_candidate = nullptr;
              alias_group->surplus_4c += alias_candidate->surplus_4c;
              alias_group->weighted_score_48 += alias_candidate->weighted_score_48;
              alias_group->unsigned_cost_tie_28 += alias_candidate->unsigned_cost_tie_28;
              alias_candidate->binding_flags |= 0x40u;
            }
          }
          if ( alias_group )
            cost_order_lower(alias_group);
        }
      }
      cost_order_unlink(&group_scan->next_in_cost_order);
    }
    result = group_scan->next_in_cost_order;
  }
  return result;
}

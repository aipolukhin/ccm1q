#include "compiler_abi.h"
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
extern SdsSourceBinding *ccm1q_cost_head;
extern int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern SdsSourceBinding *__cdecl new_group_binding();
extern struct SdsSourceBinding *__cdecl ccm1q_cost_prepend(struct SdsSourceBinding *, struct SdsSourceBinding *);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl bv_is_and_null(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern SdsSourceBinding *__cdecl cost_order_raise(SdsSourceBinding *binding);
extern SdsSourceBinding *__cdecl cost_order_unlink(SdsSourceBinding **);
extern SdsSourceBinding *__cdecl cost_order_lower(SdsSourceBinding *binding);
SdsSourceBinding *group_disjoint_bindings();

SdsSourceBinding *group_disjoint_bindings()
{
  SdsSourceBinding *result;
  SdsSourceScopeOwner *alias_owner;
  SdsSourceBinding *alias_group;
  struct SdsSourceBinding *alias_candidate;
  struct SdsSourceBinding *alias_last;
  int group_surplus;
  struct SdsSourceBinding *member;
  struct SdsSourceBinding *alias_head;
  struct SdsSourceBinding *member_slot;
  SdsBitmapChunk *union_bitmap;
  int not_full;
  SdsSourceBinding *group_last;
  struct SdsSourceBinding *candidate;
  SdsSourceBinding *group;
  unsigned int grouping_key;
  SdsSourceBinding *binding_scan;
  SdsSourceBinding *group_scan;
  const SdsBitmapChunk *full_vector;

  full_vector = bv_new(statement_count, 1);
  for ( binding_scan = ccm1q_cost_head; binding_scan && binding_scan->estimated_benefit > 0; binding_scan = binding_scan->next_in_cost_order )
  {
    grouping_key = binding_scan->grouping_key;
    if ( grouping_key && (binding_scan->binding_flags & 0x10) == 0 )
    {
      group = 0;
      union_bitmap = binding_scan->statement_index_bitmap;
      not_full = bv_cmp(union_bitmap, full_vector);
      for ( candidate = binding_scan->next_in_cost_order; not_full && candidate && candidate->estimated_benefit > 0; candidate = candidate->next_in_cost_order )
      {
        if ( candidate->grouping_key == grouping_key
          && (candidate->binding_flags & 0x10) == 0
          && bv_is_and_null(union_bitmap, candidate->statement_index_bitmap) )
        {
          if ( !group )
          {
            group = new_group_binding();
            ccm1q_cost_prepend(group, binding_scan->previous_in_cost_order);
            group->statement_index_bitmap = bv_new(statement_count, 0);
            bv_cpy(group->statement_index_bitmap, union_bitmap);
            union_bitmap = group->statement_index_bitmap;
            group->grouping_key = grouping_key;
            group->binding_flags |= 8u;
            group->group_member_chain = binding_scan;
            group_last = binding_scan;
            binding_scan->binding_flags |= 0x10u;
            binding_scan->group_member_chain = 0;
            group->weighted_score = binding_scan->weighted_score;
            group->estimated_benefit = binding_scan->estimated_benefit;
            group->unsigned_cost_tie = binding_scan->unsigned_cost_tie;
          }
          bv_or(union_bitmap, candidate->statement_index_bitmap);
          not_full = bv_cmp(union_bitmap, full_vector);
          group_last->group_member_chain = candidate;
          group_last = candidate;
          candidate->binding_flags |= 0x10u;
          candidate->group_member_chain = 0;
          group->unsigned_cost_tie += candidate->unsigned_cost_tie;
          group->weighted_score += candidate->weighted_score;
          group->estimated_benefit += candidate->estimated_benefit;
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
      group_surplus = group_scan->estimated_benefit;
      member_slot = group_scan;
      for ( member = group_scan->group_member_chain; member; member = member->group_member_chain )
      {
        cost_order_unlink(&member->next_in_cost_order);
        member->ranking_benefit = group_surplus;
        ccm1q_cost_prepend(member, member_slot);
        member_slot = member;
      }
      for ( alias_head = group_scan->group_member_chain; alias_head; alias_head = alias_head->group_member_chain )
      {
        if ( (alias_head->binding_flags & 0x40) == 0 )
        {
          alias_group = 0;
          alias_owner = alias_head->scope_or_alias_owner_candidate;
          for ( alias_candidate = alias_head->group_member_chain; alias_candidate; alias_candidate = alias_candidate->group_member_chain )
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
                alias_head->alias_next_candidate = 0;
                alias_group->ranking_benefit = alias_head->ranking_benefit;
                alias_group->estimated_benefit = alias_head->estimated_benefit;
                alias_group->weighted_score = alias_head->weighted_score;
                alias_group->scope_or_alias_owner_candidate = alias_owner;
                alias_group->cost_kind = alias_head->cost_kind;
                alias_group->unsigned_cost_tie = alias_head->unsigned_cost_tie;
              }
              alias_last->alias_next_candidate = alias_candidate;
              alias_last = alias_candidate;
              alias_candidate->alias_next_candidate = 0;
              alias_group->estimated_benefit += alias_candidate->estimated_benefit;
              alias_group->weighted_score += alias_candidate->weighted_score;
              alias_group->unsigned_cost_tie += alias_candidate->unsigned_cost_tie;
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

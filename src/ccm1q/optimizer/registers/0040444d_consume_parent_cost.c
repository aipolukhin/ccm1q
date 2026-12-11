/* 0040444d consume_parent_cost (READ: subtracts consumed counts from the parent chain, recomputes its surplus, cost_order_lower; recursive for kind 18) */
#include "ccm1q_raw.h"
extern int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");
extern int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");
extern SdsSourceBindingCandidate *__cdecl cost_order_lower(SdsSourceBindingCandidate *binding) __asm__("FUN_0040450b");
void __cdecl consume_parent_cost(SdsSourceBindingCandidate *binding, int consumed_first, int consumed_second) __asm__("FUN_0040444d");

void __cdecl consume_parent_cost(SdsSourceBindingCandidate *binding, int consumed_first, int consumed_second)
{
  int weighted_score_48; // ebx
  struct SdsSourceBindingCandidate *cost_parent_chain_34; // [esp+10h] [ebp-4h]

  cost_parent_chain_34 = binding->cost_parent_chain_34;
  if ( (cost_parent_chain_34->binding_flags & 1) == 0 )
  {
    cost_parent_chain_34->cost_count_38 -= consumed_first;
    cost_parent_chain_34->cost_count_3c -= consumed_second;
    cost_parent_chain_34->weighted_score_48 = weighted_cost(
                                                (const SdsCostPairCandidate *)&cost_parent_chain_34->cost_scale_40,
                                                (const SdsCostPairCandidate *)&cost_parent_chain_34->cost_count_38);
    weighted_score_48 = cost_parent_chain_34->weighted_score_48;
    cost_parent_chain_34->surplus_4c = weighted_score_48 - cost_threshold(cost_parent_chain_34->cost_kind_31, 1);
    cost_parent_chain_34->surplus_50 = cost_parent_chain_34->surplus_4c;
    cost_order_lower(cost_parent_chain_34);
    if ( cost_parent_chain_34->cost_kind_31 == 18 )
      consume_parent_cost(cost_parent_chain_34, consumed_first, consumed_second);
  }
}

/* 004042d7 cost_order_raise (READ: sets weighted score and surplus = score - cost_threshold(kind, 1), moves the binding before every predecessor with lower surplus or equal surplus and larger tie (unsigned_cost_tie_28)) */
#include "ccm1q_raw.h"
extern int __cdecl weighted_cost(const SdsCostPairCandidate *scales_or_null, const SdsCostPairCandidate *coefficients) __asm__("FUN_0040470d");
extern int __cdecl cost_threshold(int signed_kind, int signed_marker) __asm__("FUN_004046e1");
extern int __cdecl cost_order_unlink(_DWORD *) __asm__("FUN_004041fc");
extern _DWORD *__cdecl ccm1q_cost_prepend(_DWORD *, int) __asm__("FUN_00403cbd");
SdsSourceBindingCandidate *__cdecl cost_order_raise(SdsSourceBindingCandidate *binding) __asm__("FUN_004042d7");

SdsSourceBindingCandidate *__cdecl cost_order_raise(SdsSourceBindingCandidate *binding)
{
  int weighted_score_48; // ebx
  struct SdsSourceBindingCandidate *cost_parent_chain_34; // [esp+Ch] [ebp-20h]
  SdsSourceBindingCandidate *next_in_cost_order; // [esp+14h] [ebp-18h]
  struct SdsSourceBindingCandidate *previous_in_cost_order; // [esp+18h] [ebp-14h]
  int surplus_50; // [esp+24h] [ebp-8h]

  next_in_cost_order = binding->next_in_cost_order;
  binding->binding_flags |= 4u;
  if ( (binding->binding_flags & 0x28) == 0 )
  {
    binding->weighted_score_48 = weighted_cost(
                                   (const SdsCostPairCandidate *)&binding->cost_scale_40,
                                   (const SdsCostPairCandidate *)&binding->cost_count_38);
    weighted_score_48 = binding->weighted_score_48;
    binding->surplus_4c = weighted_score_48 - cost_threshold(binding->cost_kind_31, 1);
  }
  binding->surplus_50 = binding->surplus_4c;
  surplus_50 = binding->surplus_50;
  if ( binding->cost_kind_31 == 18 )
  {
    cost_parent_chain_34 = binding->cost_parent_chain_34;
    if ( (cost_parent_chain_34->binding_flags & 4) != 0 && binding->surplus_4c == cost_parent_chain_34->surplus_50 )
      previous_in_cost_order = cost_parent_chain_34->previous_in_cost_order;
    else
      previous_in_cost_order = binding->previous_in_cost_order;
  }
  else
  {
    previous_in_cost_order = binding->previous_in_cost_order;
  }
  while ( previous_in_cost_order
       && (previous_in_cost_order->surplus_50 < surplus_50
        || previous_in_cost_order->surplus_50 == surplus_50
        && previous_in_cost_order->unsigned_cost_tie_28 > binding->unsigned_cost_tie_28) )
    previous_in_cost_order = previous_in_cost_order->previous_in_cost_order;
  if ( previous_in_cost_order != binding->previous_in_cost_order )
  {
    cost_order_unlink(binding);
    ccm1q_cost_prepend(binding, (int)previous_in_cost_order);
  }
  return next_in_cost_order;
}

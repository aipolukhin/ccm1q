#include "compiler_abi.h"
extern int __cdecl weighted_cost(const SdsCostPair *scales_or_null, const SdsCostPair *coefficients);
extern int __cdecl cost_threshold(int signed_kind, int signed_marker);
extern int __cdecl cost_order_unlink(unsigned int *);
extern unsigned int *__cdecl ccm1q_cost_prepend(unsigned int *, int);
SdsSourceBinding *__cdecl cost_order_raise(SdsSourceBinding *binding);

SdsSourceBinding *__cdecl cost_order_raise(SdsSourceBinding *binding)
{
  int weighted_score;
  struct SdsSourceBinding *cost_parent_chain;
  SdsSourceBinding *next_in_cost_order;
  struct SdsSourceBinding *previous_in_cost_order;
  int ranking_benefit;

  next_in_cost_order = binding->next_in_cost_order;
  binding->binding_flags |= 4u;
  if ( (binding->binding_flags & 0x28) == 0 )
  {
    binding->weighted_score = weighted_cost(
                                   (const SdsCostPair *)&binding->occurrence_scale,
                                   (const SdsCostPair *)&binding->occurrence_count);
    weighted_score = binding->weighted_score;
    binding->estimated_benefit = weighted_score - cost_threshold(binding->cost_kind, 1);
  }
  binding->ranking_benefit = binding->estimated_benefit;
  ranking_benefit = binding->ranking_benefit;
  if ( binding->cost_kind == 18 )
  {
    cost_parent_chain = binding->cost_parent_chain;
    if ( (cost_parent_chain->binding_flags & 4) != 0 && binding->estimated_benefit == cost_parent_chain->ranking_benefit )
      previous_in_cost_order = cost_parent_chain->previous_in_cost_order;
    else
      previous_in_cost_order = binding->previous_in_cost_order;
  }
  else
  {
    previous_in_cost_order = binding->previous_in_cost_order;
  }
  while ( previous_in_cost_order
       && (previous_in_cost_order->ranking_benefit < ranking_benefit
        || previous_in_cost_order->ranking_benefit == ranking_benefit
        && previous_in_cost_order->unsigned_cost_tie > binding->unsigned_cost_tie) )
    previous_in_cost_order = previous_in_cost_order->previous_in_cost_order;
  if ( previous_in_cost_order != binding->previous_in_cost_order )
  {
    cost_order_unlink(binding);
    ccm1q_cost_prepend(binding, (int)previous_in_cost_order);
  }
  return next_in_cost_order;
}

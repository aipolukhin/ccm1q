#include "compiler_abi.h"
extern int __cdecl cost_order_unlink(unsigned int *);
extern unsigned int *__cdecl ccm1q_cost_prepend(unsigned int *, int);
SdsSourceBinding *__cdecl cost_order_lower(SdsSourceBinding *binding);

SdsSourceBinding *__cdecl cost_order_lower(SdsSourceBinding *binding)
{
  SdsSourceBinding *previous_in_cost_order;
  SdsSourceBinding *last_above;
  struct SdsSourceBinding *successor;
  int ranking_benefit;

  ranking_benefit = binding->ranking_benefit;
  last_above = binding;
  for ( successor = binding->next_in_cost_order;
        successor
     && (successor->ranking_benefit > ranking_benefit
      || successor->ranking_benefit == ranking_benefit && successor->unsigned_cost_tie > binding->unsigned_cost_tie);
        successor = successor->next_in_cost_order )
  {
    last_above = successor;
  }
  if ( last_above == binding )
    return binding;
  previous_in_cost_order = binding->previous_in_cost_order;
  cost_order_unlink(binding);
  ccm1q_cost_prepend(binding, (int)last_above);
  return previous_in_cost_order;
}

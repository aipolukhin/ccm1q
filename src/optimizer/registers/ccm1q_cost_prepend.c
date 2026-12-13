#include "cost_order.h"

void ccm1q_cost_prepend(SdsSourceBinding *binding, SdsSourceBinding *previous)
{
  SdsSourceBinding **link = previous ? &previous->next_in_cost_order : &ccm1q_cost_head;
  binding->previous_in_cost_order = previous;
  binding->next_in_cost_order = *link;
  if ( *link )
    (*link)->previous_in_cost_order = binding;
  *link = binding;
}

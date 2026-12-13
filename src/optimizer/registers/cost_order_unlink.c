#include "compiler_abi.h"
#include "cost_order.h"

void cost_order_unlink(SdsSourceBinding *binding)
{
  SdsSourceBinding *next = binding->next_in_cost_order;
  SdsSourceBinding *previous = binding->previous_in_cost_order;
  if ( next )
    next->previous_in_cost_order = previous;
  if ( previous )
    previous->next_in_cost_order = next;
  else
    ccm1q_cost_head = next;
}

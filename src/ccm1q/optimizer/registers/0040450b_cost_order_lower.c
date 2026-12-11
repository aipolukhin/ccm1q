/* 0040450b cost_order_lower (READ: moves the binding after the successors with higher surplus (or equal surplus and larger tie)) */
#include "ccm1q_raw.h"
extern int __cdecl cost_order_unlink(_DWORD *) __asm__("FUN_004041fc");
extern _DWORD *__cdecl ccm1q_cost_prepend(_DWORD *, int) __asm__("FUN_00403cbd");
SdsSourceBindingCandidate *__cdecl cost_order_lower(SdsSourceBindingCandidate *binding) __asm__("FUN_0040450b");

SdsSourceBindingCandidate *__cdecl cost_order_lower(SdsSourceBindingCandidate *binding)
{
  SdsSourceBindingCandidate *previous_in_cost_order; // [esp+10h] [ebp-18h]
  SdsSourceBindingCandidate *last_above; // [esp+14h] [ebp-14h]
  struct SdsSourceBindingCandidate *successor; // [esp+1Ch] [ebp-Ch]
  int surplus_50; // [esp+20h] [ebp-8h]

  surplus_50 = binding->surplus_50;
  last_above = binding;
  for ( successor = binding->next_in_cost_order;
        successor
     && (successor->surplus_50 > surplus_50
      || successor->surplus_50 == surplus_50 && successor->unsigned_cost_tie_28 > binding->unsigned_cost_tie_28);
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

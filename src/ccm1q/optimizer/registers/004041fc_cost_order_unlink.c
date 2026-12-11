/* 004041fc cost_order_unlink (READ: unlinks a binding from the cost order (ccm1q_cost_head)) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *ccm1q_cost_head __asm__("DAT_004b7094");
int __cdecl cost_order_unlink(_DWORD *binding) __asm__("FUN_004041fc");

int __cdecl cost_order_unlink(_DWORD *binding)
{
  int result; // eax

  if ( *binding )
    *(_DWORD *)(*binding + 20) = binding[5];
  result = *binding;
  if ( binding[5] )
    *(_DWORD *)binding[5] = *binding;
  else
    ccm1q_cost_head = *binding;
  return result;
}

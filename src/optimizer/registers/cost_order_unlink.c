#include "compiler_abi.h"
extern SdsSourceBinding *ccm1q_cost_head;
int __cdecl cost_order_unlink(unsigned int *binding);

int __cdecl cost_order_unlink(unsigned int *binding)
{
  int result;

  if ( *binding )
    *(unsigned int *)(*binding + 20) = binding[5];
  result = *binding;
  if ( binding[5] )
    *(unsigned int *)binding[5] = *binding;
  else
    ccm1q_cost_head = *binding;
  return result;
}

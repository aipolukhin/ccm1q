#include "compiler_abi.h"
extern SdsSourceScopeOwner *scope_owner_list;
extern unsigned int *__cdecl ccm1q_cost_prepend(unsigned int *, int);
int enqueue_owner_bindings();

int enqueue_owner_bindings()
{
  int result;
  unsigned int *first_chain_binding;
  unsigned int *second_chain_binding;
  int owner;

  result = scope_owner_list;
  for ( owner = scope_owner_list; owner; owner = *(unsigned int *)owner )
  {
    if ( *(unsigned int *)(owner + 32) == -1 && (*(unsigned char *)(owner + 20) & 0x24) == 0 )
    {
      if ( *(unsigned int *)(owner + 36) && (*(unsigned char *)(*(unsigned int *)(owner + 36) + 9) & 3) != 0 )
        *(unsigned int *)(*(unsigned int *)(owner + 36) + 8) |= 0x20000u;
    }
    else if ( *(unsigned int *)(owner + 92) || *(unsigned int *)(owner + 88) )
    {
      *(unsigned int *)(*(unsigned int *)(owner + 36) + 8) |= 0x20000u;
    }
    for ( first_chain_binding = *(unsigned int **)(owner + 92); first_chain_binding; first_chain_binding = (unsigned int *)first_chain_binding[1] )
    {
      if ( !first_chain_binding[8] )
        ccm1q_cost_prepend(first_chain_binding, 0);
    }
    for ( second_chain_binding = *(unsigned int **)(owner + 88); second_chain_binding; second_chain_binding = (unsigned int *)second_chain_binding[1] )
    {
      if ( !second_chain_binding[8] )
        ccm1q_cost_prepend(second_chain_binding, 0);
    }
    result = *(unsigned int *)owner;
  }
  return result;
}
